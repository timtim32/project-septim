# x86 build with the portable toolchains in .\toolchain (no Visual Studio install).
#   vs2005 - VC++ 2005 Express RTM (cl 14.00.50727.42) -> Oblivion.sln
#   vc71   - VC++ Toolkit 2003 (cl 13.10.3052)        -> Havok.sln (via build_havok.py)
#   psdk   - Platform SDK for Windows Server 2003 R2 (March 2006)
#   dxsdk_oct2005 - DirectX 9.0 SDK (October 2005)
# usage: powershell -File toolchain\build.ps1 [-Config "Release"|"Release GOG"] [-SkipHavok] [-Rebuild] [-FpsUnlock]
param(
    [string]$Config = "Release",
    [switch]$SkipHavok,
    [switch]$Rebuild,
    [switch]$FpsUnlock
)
$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $PSScriptRoot
$TC = $PSScriptRoot
$VS = Join-Path $TC "vs2005"
$PSDK = Join-Path $TC "psdk"

if (-not $SkipHavok) {
    $havokArgs = @("-I", (Join-Path $TC "build_havok.py"))
    if ($Rebuild) { $havokArgs += "--clean" }
    & python @havokArgs
    if ($LASTEXITCODE -ne 0) { throw "Havok build failed" }
}

$env:PATH = "$VS\Common7\IDE;$VS\VC\bin;$PSDK\Bin;$env:PATH"
$env:INCLUDE = "$VS\VC\include;$PSDK\Include"
$env:LIB = "$VS\VC\lib;$PSDK\Lib"

# -FpsUnlock defines VIBLIVION via the CL env var, which vcbuild can't see: a mode switch forces a rebuild.
$env:CL = $(if ($FpsUnlock) { "/DVIBLIVION_FPS_UNLOCK" } else { "" })
$modeFile = Join-Path $Root "build\vs\$Config\.buildmode"
$mode = $(if ($FpsUnlock) { "fpsunlock" } else { "retail" })
$lastMode = $(if (Test-Path $modeFile) { (Get-Content $modeFile -Raw).Trim() } else { "retail" })
if ($lastMode -ne $mode -and -not $Rebuild) {
    Write-Host "Build mode changed ($lastMode -> $mode): rebuilding $Config."
    $Rebuild = $true
}

$vcbuildArgs = @("/useenv", "/nologo")
if ($Rebuild) { $vcbuildArgs += "/rebuild" }
$vcbuildArgs += @((Join-Path $Root "Oblivion.sln"), "$Config|Win32")
$exe = Join-Path $Root "build\vs\$Config\Oblivion.exe"
$start = Get-Date
& (Join-Path $VS "VC\vcpackages\vcbuild.exe") @vcbuildArgs
$code = $LASTEXITCODE
# The forced link (/FORCE:MULTIPLE /FORCE:UNRESOLVED) exits non-zero even when the exe is written.
if ($code -ne 0) {
    if ((Test-Path $exe) -and (Get-Item $exe).LastWriteTime -ge $start) {
        Write-Warning "vcbuild exited $code (forced link with unresolved externals) but the exe was produced."
    } else {
        throw "Oblivion build failed (vcbuild exit $code)"
    }
}
New-Item -ItemType Directory -Force (Split-Path $modeFile) | Out-Null
Set-Content -Path $modeFile -Value $mode -Encoding ascii
Write-Host "Built ($mode): $exe"
