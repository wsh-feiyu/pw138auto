# patch_exe.ps1 —— 给 138 elementclient.exe 打补丁，加载 AutoPolicyBridge.dll 实现 152 F12 挂机
#
# 原理（详见同目录 patch方案.md）：
#   138 客户端为固定基址 0x400000、无 ASLR/DEP 的 PE32。在文件末尾新增一个可执行区段 .ap，
#   内放一段入口 trampoline：LoadLibrary("AutoPolicyBridge.dll") 后接原入口函数前 5 字节
#   （push ebp; mov ebp,esp; push -1），再跳回原入口 +5。桥接 DLL 的 DllMain 会在游戏主线程
#   重定向 CECGameRun::Tick 的唯一调用点，从而把 152 挂机策略接入 138。
#
# 用法（PowerShell，UTF-8 BOM）：
#   .\patch_exe.ps1                     # 仅生成 patched 副本到 .temp，不覆盖游戏目录
#   .\patch_exe.ps1 -Out <路径>        # 指定输出路径
#   .\patch_exe.ps1 -Deploy            # 输出到 138 element 目录（先备份原始 exe）
#   .\patch_exe.ps1 -Restore           # 用备份还原 138 element 目录的原始 exe
#   .\patch_exe.ps1 -VerifyOnly        # 只校验现有输入是否可安全打补丁
#
# 幂等：始终从首次运行保存的原始备份重建，重复运行结果一致；-Deploy 前会先还原备份再应用。
param(
    [string]$Source = (Join-Path $PSScriptRoot '..\..\138客户端-版本号1274\element\elementclient.exe'),
    [string]$Out,
    [string]$DllName = 'AutoPolicyBridge.dll',
    [string]$BackupDir = (Join-Path $PSScriptRoot '.temp'),
    [switch]$Deploy,
    [switch]$Restore,
    [switch]$VerifyOnly
)
$ErrorActionPreference = 'Stop'

$ImageBase  = 0x400000
$EntryRva   = 0x5C9CE0      # entry point RVA
$CallSite   = 0x4381DF      # `call sub_43D660`（CECGameRun::Tick 唯一调用点）
$CallNext   = 0x4381E4      # 该 call 下一条指令
$TickVa     = 0x43D660      # sub_43D660
$LoadLibIat = 0xA1F23C      # KERNEL32!LoadLibraryA 的 IAT 槽（绝对 VA）
$NewRva     = 0x767000      # 新增 .ap 区段 RVA（紧邻 .rsrc 之后，已按 0x1000 对齐）
$FileAlign  = 0x1000

$orig = Resolve-Path $Source -ErrorAction SilentlyContinue
if (-not $orig) { throw "找不到源 exe：$Source" }
$source = $orig.Path

# 备份目录
New-Item -ItemType Directory -Force -Path $BackupDir | Out-Null
$backup = Join-Path $BackupDir 'elementclient.exe.bak'

if ($Restore) {
    if (-not (Test-Path $backup)) { throw "没有可还原的备份：$backup" }
    Copy-Item $backup $source -Force
    Write-Host "已用备份还原原始 exe -> $source"
    return
}

function Write-U32([byte[]]$b, [int]$off, [uint32]$v) {
    $b[$off] = $v -band 0xFF; $b[$off+1] = ($v -shr 8) -band 0xFF
    $b[$off+2] = ($v -shr 16) -band 0xFF; $b[$off+3] = ($v -shr 24) -band 0xFF
}
function Read-U32([byte[]]$b, [int]$off) { return [System.BitConverter]::ToUInt32($b, $off) }
function Read-U16([byte[]]$b, [int]$off) { return [System.BitConverter]::ToUInt16($b, $off) }

# 解析 PE 并做安全检查；返回哈希表供后续使用
function Read-Pe([byte[]]$d) {
    if ($d[0] -ne 0x4D -or $d[1] -ne 0x5A) { throw '不是 MZ 文件' }
    $pe = Read-U32 $d 0x3C
    if ($pe -ge $d.Length -or $d[$pe] -ne 0x50 -or $d[$pe+1] -ne 0x45) { throw '不是 PE 文件' }
    $machine = Read-U16 $d ($pe+4)
    if ($machine -ne 0x14C) { throw "不是 x86（Machine=0x{0:X}）" -f $machine }
    $nSec = Read-U16 $d ($pe+6)
    $optSize = Read-U16 $d ($pe+20)
    $opt = $pe + 24
    $magic = Read-U16 $d $opt
    if ($magic -ne 0x10B) { throw '不是 PE32' }
    $imageBase = Read-U32 $d ($opt+28)
    if ($imageBase -ne $ImageBase) { throw "基址不是 0x{0:X}" -f $imageBase }
    $sizeImg = Read-U32 $d ($opt+56)
    $dllChar = Read-U16 $d ($opt+70)
    if (($dllChar -band 0x40) -ne 0) { throw 'EXE 启用 ASLR，固定地址假设失效' }
    $sec = $opt + $optSize
    $sections = @()
    for ($i=0; $i -lt $nSec; $i++) {
        $o = $sec + $i*40
        $name = [System.Text.Encoding]::ASCII.GetString($d, $o, 8).TrimEnd([char]0)
        $sections += [pscustomobject]@{
            Name=$name; VA=Read-U32 $d ($o+12); VSize=Read-U32 $d ($o+8)
            RawPtr=Read-U32 $d ($o+20); RawSize=Read-U32 $d ($o+16)
        }
    }
    return [pscustomobject]@{
        Pe=$pe; Opt=$opt; NSec=$nSec; Sec=$sec; OptSize=$optSize
        SizeImg=$sizeImg; Sections=$sections
    }
}
function RvaToOff([byte[]]$d, [pscustomobject]$pe, [uint32]$rva) {
    foreach ($s in $pe.Sections) {
        if ($rva -ge $s.VA -and $rva -lt ($s.VA + $s.VSize)) {
            return [int]($s.RawPtr + ($rva - $s.VA))
        }
    }
    return -1
}

# ---- 安全检查：入口、调用点、IAT、区段 -------------------------------------------------
$data = [System.IO.File]::ReadAllBytes($source)
$pe = Read-Pe $data

$entryOff = RvaToOff $data $pe $EntryRva
if ($entryOff -lt 0) { throw '入口点不在已映射区段内' }
$pro = $data[$entryOff..($entryOff+4)]
if (-not ($pro[0] -eq 0x55 -and $pro[1] -eq 0x8B -and $pro[2] -eq 0xEC -and $pro[3] -eq 0x6A -and $pro[4] -eq 0xFF)) {
    throw ("入口前 5 字节与预期不符（{0}），可能客户端版本已变" -f (($pro | ForEach-Object { $_.ToString('X2') }) -join ' '))
}
$callOff = RvaToOff $data $pe ($CallSite - $ImageBase)
if ($callOff -lt 0 -or $data[$callOff] -ne 0xE8) { throw '找不到 Tick 调用点' }
$rel = [int](Read-U32 $data ($callOff+1))
if (($CallNext + $rel) -ne $TickVa) { throw "Tick 调用点目标不符（0x{0:X}）" -f ($CallNext + $rel) }
$loadOff = RvaToOff $data $pe ($LoadLibIat - $ImageBase)
if ($loadOff -lt 0) { throw '找不到 LoadLibraryA IAT 槽' }

# 新增区段必须有空间：区段表可容纳 +1，且 NewRva 在现有 SizeOfImage 之后
if (($pe.Sec + ($pe.NSec+1)*40) -gt 0x1000) { throw 'PE 头区段表空间不足' }
if ($NewRva -lt $pe.SizeImg) { throw '新增区段 RVA 与现有映像重叠' }
if (($NewRva -band ($FileAlign-1)) -ne 0) { throw '新增区段 RVA 未按文件对齐' }
# 校验现有区段不越过 NewRva
foreach ($s in $pe.Sections) { if (($s.VA + $s.VSize) -gt $NewRva) { throw "区段 $($s.Name) 越过新增 RVA" } }

if ($VerifyOnly) { Write-Host "OK：入口、Tick 调用点、IAT、区段空间均可安全打补丁。"; return }

# ---- 备份（幂等：只在首次运行保存原始文件） -------------------------------------------
if (-not (Test-Path $backup)) {
    Copy-Item $source $backup -Force
    Write-Host "已备份原始 exe -> $backup"
} else {
    Write-Host "复用已有备份 -> $backup"
}

# ---- 从原始备份重建补丁结果 -----------------------------------------------------------
$d = [System.IO.File]::ReadAllBytes($backup)
$pe = Read-Pe $d

# 计算新增区段
$stubRva  = $NewRva                    # .ap 区段起始 = stub 起始
$dllName  = $DllName + [char]0
$dllBytes = [System.Text.Encoding]::ASCII.GetBytes($dllName)
$stubLen  = 21
$stubVa   = $ImageBase + $stubRva
$dllVa    = $stubVa + $stubLen
$entryVa  = $ImageBase + $EntryRva
# E9 的 rel32 以“下一条指令地址”为基准（stub 内第 17 字节起，指令长 5 → 基准为 dllVa）
$diff = [int64]$entryVa + 5 - [int64]$dllVa
if ($diff -lt 0) { $diff += 0x100000000 }
$jmpRel = [uint32]$diff
# 组装新增区段数据（List[byte] 避免 PowerShell 数组创建的类型怪癖）
$payload = [System.Collections.Generic.List[byte]]::new()
$payload.Add(0x68); foreach ($b in [System.BitConverter]::GetBytes([uint32]$dllVa)) { $payload.Add($b) }
$payload.Add(0xFF); $payload.Add(0x15); foreach ($b in [System.BitConverter]::GetBytes([uint32]$LoadLibIat)) { $payload.Add($b) }
$payload.Add(0x55); $payload.Add(0x8B); $payload.Add(0xEC); $payload.Add(0x6A); $payload.Add(0xFF)
$payload.Add(0xE9); foreach ($b in [System.BitConverter]::GetBytes([uint32]$jmpRel)) { $payload.Add($b) }
foreach ($b in $dllBytes) { $payload.Add($b) }
$payloadArr = $payload.ToArray()
$rawSize = [int]([Math]::Ceiling($payloadArr.Length / $FileAlign) * $FileAlign)
$rawPtr  = [int]([Math]::Ceiling($d.Length / $FileAlign) * $FileAlign)
$newSize = $rawPtr + $rawSize

# ---- 写出结果（FileStream，逐段写，避免大数组） -------------------------------------
$resultPath = $null
if ($Deploy) {
    $resultPath = Join-Path (Split-Path $source -Parent) 'elementclient.exe'
} else {
    if (-not $Out) { $Out = Join-Path $BackupDir 'elementclient_ap.exe' }
    $resultPath = $Out
}
$fs = [System.IO.FileStream]::new($resultPath, [System.IO.FileMode]::Create)
try {
    $fs.Write($d, 0, $d.Length)
    $fs.Seek($rawPtr, [System.IO.SeekOrigin]::Begin) | Out-Null
    $fs.Write($payloadArr, 0, $payloadArr.Length)
    $pad = $rawSize - $payloadArr.Length
    while ($pad -gt 0) { $fs.WriteByte(0); $pad-- }
    # 更新头：段数、SizeOfImage、校验和
    $fs.Seek(($pe.Pe+6), [System.IO.SeekOrigin]::Begin) | Out-Null
    $fs.Write([System.BitConverter]::GetBytes([uint16]($pe.NSec+1)), 0, 2)
    $fs.Seek(($pe.Opt+56), [System.IO.SeekOrigin]::Begin) | Out-Null
    $fs.Write([System.BitConverter]::GetBytes([uint32]($NewRva + $rawSize)), 0, 4)
    $fs.Seek(($pe.Opt+64), [System.IO.SeekOrigin]::Begin) | Out-Null
    $fs.Write([System.BitConverter]::GetBytes([uint32]0), 0, 4)
    # 写 .ap 区段头
    $secHdr = $pe.Sec + $pe.NSec*40
    $fs.Seek($secHdr, [System.IO.SeekOrigin]::Begin) | Out-Null
    $nameBytes = [System.Text.Encoding]::ASCII.GetBytes('.ap')
    $fs.Write($nameBytes, 0, [Math]::Min(8, $nameBytes.Length))
    foreach ($item in @(
        @{Off=8;  Val=[uint32]$rawSize;  Len=4},   # VirtualSize
        @{Off=12; Val=[uint32]$NewRva;   Len=4},   # VirtualAddress
        @{Off=16; Val=[uint32]$rawSize;  Len=4},   # SizeOfRawData
        @{Off=20; Val=[uint32]$rawPtr;   Len=4},   # PointerToRawData
        @{Off=36; Val=[uint32]0x60000020; Len=4}   # CNT_CODE|MEM_EXECUTE|MEM_READ
    )) {
        $fs.Seek(($secHdr + $item.Off), [System.IO.SeekOrigin]::Begin) | Out-Null
        $fs.Write([System.BitConverter]::GetBytes($item.Val), 0, $item.Len)
    }
    # 入口点改为 jmp stub（E9 rel32，覆盖原 5 字节）
    $entryJmp = [uint32]($stubVa - $entryVa - 5)
    $fs.Seek($entryOff, [System.IO.SeekOrigin]::Begin) | Out-Null
    $fs.WriteByte(0xE9)
    $fs.Write([System.BitConverter]::GetBytes($entryJmp), 0, 4)
    $fs.Flush()
} finally {
    $fs.Close()
}
Write-Host "已生成补丁 exe -> $resultPath"

# ---- 回读校验 -------------------------------------------------------------------------
$chk = [System.IO.File]::ReadAllBytes($resultPath)
$chkPe = Read-Pe $chk
$chkEntry = RvaToOff $chk $chkPe $EntryRva
if ($chk[$chkEntry] -ne 0xE9) { throw '校验失败：入口未改为跳转' }
$chkTarget = [int](Read-U32 $chk ($chkEntry+1)) + ($ImageBase + $EntryRva + 5)
if ($chkTarget -ne $stubVa) { throw "校验失败：入口跳转目标 0x{0:X} != 0x{1:X}" -f $chkTarget, $stubVa }
Write-Host ("校验通过：入口 -> 0x{0:X}，新增区段 .ap @ 0x{1:X}，共 {2} 字节" -f $stubVa, $NewRva, $newSize)
