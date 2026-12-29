param([string]$Toolchain = 'C:/msys64/mingw32/bin',
      [string]$LuaDir = 'D:/Downloads/PWClient-152-main/PWClient152/Libraries/lua5.1')
$ErrorActionPreference = 'Stop'
$oldPath = $env:Path
try {
    $env:Path = "$Toolchain;$oldPath"
    $build = Join-Path $PSScriptRoot 'build-x86'
    & "$Toolchain/cmake.exe" -S $PSScriptRoot -B $build -G Ninja "-DLUA_DIR=$LuaDir" -DCMAKE_BUILD_TYPE=Release
    if ($LASTEXITCODE) { throw 'CMake configuration failed' }
    & "$Toolchain/cmake.exe" --build $build --parallel 5
    if ($LASTEXITCODE) { throw 'Build failed' }
    & "$Toolchain/ctest.exe" --test-dir $build --output-on-failure --no-tests=error
    if ($LASTEXITCODE) { throw 'Tests failed' }
} finally { $env:Path = $oldPath }
