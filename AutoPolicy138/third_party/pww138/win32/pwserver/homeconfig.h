#pragma once
#include "common.h"

inline std::string homeconfig_base64(const std::wstring &value)
{
	int bytes = (int)(value.size() * sizeof(wchar_t));
	std::string encoded(4 * ((bytes + 2) / 3) + 1, '\0');
	int n = EVP_EncodeBlock(reinterpret_cast<unsigned char *>(&encoded[0]),
	                        reinterpret_cast<const unsigned char *>(value.data()), bytes);
	encoded.resize(n);
	return encoded;
}

inline bool ensure_homeconfig(const std::string &templates, const std::string &workdir)
{
	if (dir_exists(workdir + "\\homeconfig")) return true;
	std::string script = "$zipPath=[Text.Encoding]::Unicode.GetString([Convert]::FromBase64String('" +
		homeconfig_base64(widen(templates + "\\homeconfig.zip")) + "'));\n" +
		"$parent=[Text.Encoding]::Unicode.GetString([Convert]::FromBase64String('" +
		homeconfig_base64(widen(workdir)) + "'));\n";
	script += R"PS(
$ErrorActionPreference='Stop'
$ProgressPreference='SilentlyContinue'
[Console]::OutputEncoding=New-Object Text.UTF8Encoding($false)
$tmp=$null
$archive=$null
$inputFile=$null
$code=0
try {
    $parent=[IO.Path]::GetFullPath($parent)
    $target=[IO.Path]::Combine($parent,'homeconfig')
    if ([IO.Directory]::Exists($target)) { exit 0 }
    if ([IO.File]::Exists($target)) { throw 'homeconfig exists but is not a directory' }
    Add-Type -AssemblyName System.IO.Compression
    $inputFile=[IO.File]::Open($zipPath,[IO.FileMode]::Open,[IO.FileAccess]::Read,[IO.FileShare]::Read)
    $archive=New-Object IO.Compression.ZipArchive($inputFile,[IO.Compression.ZipArchiveMode]::Read,$false)
    if ($archive.Entries.Count -eq 0) { throw 'empty homeconfig ZIP' }
    $seen=New-Object 'Collections.Generic.HashSet[string]' ([StringComparer]::OrdinalIgnoreCase)
    $files=0
    foreach ($entry in $archive.Entries) {
        $name=$entry.FullName
        if ($name.Contains('\') -or -not $name.StartsWith('homeconfig/',[StringComparison]::Ordinal)) {
            throw ('invalid ZIP path: '+$name)
        }
        $relative=$name.TrimEnd('/')
        foreach ($part in $relative.Split('/')) {
            if ($part -eq '' -or $part -eq '.' -or $part -eq '..' -or
                $part -match '[\x00-\x1f<>:"|?*]' -or $part.EndsWith('.') -or $part.EndsWith(' ') -or
                $part -match '^(?i:CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9])(?:\.|$)') {
                throw ('unsafe ZIP path: '+$name)
            }
        }
        if (-not $seen.Add($relative)) { throw ('duplicate ZIP path: '+$name) }
        $attr=[BitConverter]::ToUInt32([BitConverter]::GetBytes([int]$entry.ExternalAttributes),0)
        $type=($attr -shr 16) -band 61440
        if (($type -ne 0 -and $type -ne 32768 -and $type -ne 16384) -or ($attr -band 1024)) {
            throw ('ZIP link or special file rejected: '+$name)
        }
        if ($name.EndsWith('/')) {
            if ($entry.Length -ne 0 -or $type -eq 32768) { throw ('invalid ZIP directory: '+$name) }
        } else {
            if ($type -eq 16384) { throw ('invalid ZIP file: '+$name) }
            $files++
        }
    }
    if ($files -eq 0) { throw 'homeconfig ZIP contains no files' }
    [void][IO.Directory]::CreateDirectory($parent)
    $candidate=[IO.Path]::Combine($parent,'.homeconfig-'+[Guid]::NewGuid().ToString('N'))
    if ([IO.Directory]::Exists($candidate) -or [IO.File]::Exists($candidate)) { throw 'temporary directory already exists' }
    [void][IO.Directory]::CreateDirectory($candidate)
    $tmp=$candidate
    $prefix=$tmp+[IO.Path]::DirectorySeparatorChar
    foreach ($entry in $archive.Entries) {
        $dest=[IO.Path]::GetFullPath([IO.Path]::Combine($tmp,$entry.FullName.Replace('/','\')))
        if (-not $dest.StartsWith($prefix,[StringComparison]::OrdinalIgnoreCase)) { throw 'ZIP path escapes temporary directory' }
        if ($entry.FullName.EndsWith('/')) { [void][IO.Directory]::CreateDirectory($dest); continue }
        [void][IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($dest))
        $source=$null
        $output=$null
        try {
            $source=$entry.Open()
            $output=[IO.File]::Open($dest,[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,[IO.FileShare]::None)
            $source.CopyTo($output)
            if ($output.Length -ne $entry.Length) { throw ('ZIP entry size mismatch: '+$entry.FullName) }
        } finally {
            if ($output) { $output.Dispose() }
            if ($source) { $source.Dispose() }
        }
    }
    $archive.Dispose()
    $archive=$null
    $inputFile.Dispose()
    $inputFile=$null
    if (-not [IO.Directory]::Exists($target)) {
        $moved=$false
        for ($attempt=0; $attempt -lt 8; $attempt++) {
            try { [IO.Directory]::Move([IO.Path]::Combine($tmp,'homeconfig'),$target); $moved=$true; break }
            catch { if ($attempt -eq 7) { throw }; Start-Sleep -Milliseconds 250 }
        }
        if (-not $moved) { throw 'cannot publish homeconfig directory' }
        [Console]::Out.WriteLine('homeconfig extracted: '+$files+' files')
    }
} catch {
    [Console]::Out.WriteLine('homeconfig initialization failed: '+$_.Exception.Message)
    $code=1
} finally {
    if ($archive) { $archive.Dispose() }
    if ($inputFile) { $inputFile.Dispose() }
    if ($tmp) {
        try { [IO.Directory]::Delete($tmp,$true) } catch {
            [Console]::Out.WriteLine('homeconfig temporary cleanup failed: '+$_.Exception.Message)
            $code=1
        }
    }
}
exit $code
)PS";
	wchar_t system[MAX_PATH];
	UINT n = GetSystemDirectoryW(system, MAX_PATH);
	if (!n || n >= MAX_PATH) {
		ERR("homeconfig 初始化失败：无法定位 Windows PowerShell（错误 %lu）", GetLastError());
		return false;
	}
	std::wstring exe = std::wstring(system) + L"\\WindowsPowerShell\\v1.0\\powershell.exe";
	std::wstring cmd = L"\"" + exe + L"\" -NoLogo -NoProfile -NonInteractive -EncodedCommand " +
		widen(homeconfig_base64(widen(script)));
	SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
	HANDLE rd = NULL, wr = NULL;
	if (!CreatePipe(&rd, &wr, &sa, 0)) {
		ERR("homeconfig 初始化失败：无法创建 PowerShell 输出管道（错误 %lu）", GetLastError());
		return false;
	}
	SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
	HANDLE nul = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &sa, OPEN_EXISTING, 0, NULL);
	STARTUPINFOW si = {};
	si.cb = sizeof(si);
	si.dwFlags = STARTF_USESTDHANDLES;
	si.hStdInput = nul;
	si.hStdOutput = wr;
	si.hStdError = wr;
	PROCESS_INFORMATION pi = {};
	BOOL ok = CreateProcessW(exe.c_str(), &cmd[0], NULL, NULL, TRUE, CREATE_NO_WINDOW,
	                         NULL, NULL, &si, &pi);
	DWORD error = GetLastError();
	CloseHandle(wr);
	if (nul != INVALID_HANDLE_VALUE) CloseHandle(nul);
	if (!ok) {
		CloseHandle(rd);
		ERR("homeconfig 初始化失败：无法启动 Windows PowerShell（错误 %lu）", error);
		return false;
	}
	CloseHandle(pi.hThread);
	std::string output;
	char buf[4096];
	DWORD count = 0;
	while (ReadFile(rd, buf, sizeof(buf), &count, NULL) && count) {
		if (output.size() < 16384) output.append(buf, std::min<size_t>(count, 16384 - output.size()));
	}
	CloseHandle(rd);
	WaitForSingleObject(pi.hProcess, INFINITE);
	DWORD code = 1;
	GetExitCodeProcess(pi.hProcess, &code);
	CloseHandle(pi.hProcess);
	if (code != 0 || !dir_exists(workdir + "\\homeconfig")) {
		ERR("homeconfig 初始化失败，已停止初始化（PowerShell 退出码 %lu）：%s", code, to_utf8_display(trim(output)).c_str());
		return false;
	}
	INFO("homeconfig 已就绪：%s", to_utf8_display(trim(output)).c_str());
	return true;
}
