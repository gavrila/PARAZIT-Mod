param(
    [ValidateSet('amd64', 'i386')]
    [string]$Architecture = 'amd64',
    [string]$MsysRoot = 'C:/msys64',
    [string]$LlvmBin = "$env:USERPROFILE/emsdk/upstream/bin",
    [ValidateRange(1, 128)]
    [int]$Jobs = 8
)
$ErrorActionPreference = 'Stop'
$repo = Split-Path $PSScriptRoot -Parent
$python = (Get-Command python.exe -ErrorAction Stop).Source
$bash = Join-Path $MsysRoot 'usr/bin/bash.exe'
foreach ($tool in @($bash, "$LlvmBin/clang++.exe", "$LlvmBin/lld.exe", "$LlvmBin/llvm-ar.exe")) {
    if (!(Test-Path -LiteralPath $tool)) { throw "Tool missing: $tool" }
}
$platform = if ($Architecture -eq 'amd64') { 'linux64' } else { 'linux' }
$crossDirectory = if ($Architecture -eq 'amd64') { 'linux-cross' } else { 'linux-cross-i386' }
$suffix = if ($Architecture -eq 'amd64') { '*.mp.x86_64.so' } else { '*.mp.i386.so' }
$outputName = if ($Architecture -eq 'amd64') { 'linux64' } else { 'linux32' }
Push-Location $repo
$saved = @{}
foreach ($name in @('PARAZIT_LLVM_BIN','PARAZIT_REPO','PARAZIT_CXX','PARAZIT_AR','PARAZIT_JOBS','PARAZIT_ZSTD','PARAZIT_LINUX_ARCH','PARAZIT_LINUX_PLATFORM')) {
    $saved[$name] = [Environment]::GetEnvironmentVariable($name, 'Process')
}
try {
    $env:PARAZIT_ZSTD = "$MsysRoot/usr/bin/zstd.exe"
    & $python "$PSScriptRoot/setup_linux_sysroot.py" --arch $Architecture
    if ($LASTEXITCODE) { throw 'Linux sysroot preparation failed' }
    Copy-Item -LiteralPath "$LlvmBin/lld.exe" -Destination "build/$crossDirectory/ld.lld.exe"
    $env:PARAZIT_LLVM_BIN = $LlvmBin
    $env:PARAZIT_REPO = $repo.Replace('\','/')
    $env:PARAZIT_CXX = '"' + $python.Replace('\','/') + '" "' + $PSScriptRoot.Replace('\','/') + '/linux_cross_cxx.py"'
    $env:PARAZIT_AR = '"' + $LlvmBin.Replace('\','/') + '/llvm-ar.exe"'
    $env:PARAZIT_JOBS = [string]$Jobs
    $env:PARAZIT_LINUX_ARCH = $Architecture
    $env:PARAZIT_LINUX_PLATFORM = $platform
    & $bash -lc 'cd "$PARAZIT_REPO" && make PLATFORM="$PARAZIT_LINUX_PLATFORM" VARIANT=release CXX="$PARAZIT_CXX" AR="$PARAZIT_AR" -j"$PARAZIT_JOBS" all'
    if ($LASTEXITCODE) { throw 'Linux build failed' }
    $buildVersion = & $python -c "import sys; sys.path.insert(0, 'build-tools'); from stage_server_files import version; print(version())"
    if ($LASTEXITCODE -ne 0 -or $buildVersion -notmatch '^\d+\.\d+\.\d+$') { throw 'Could not determine package version' }
    $output = "release/$outputName-$buildVersion"
    New-Item -ItemType Directory -Force $output | Out-Null
    foreach ($module in @('cgame','game','ui')) {
        $files = @(Get-ChildItem "build.$platform-release/$module" -Filter $suffix)
        if ($files.Count -ne 1) { throw "Expected one built Linux module in $module, found $($files.Count)" }
        $files | Copy-Item -Destination $output
    }
    Get-ChildItem $output -Filter '*.so' | Get-FileHash -Algorithm SHA256 | ForEach-Object {
        $_.Hash.ToLower() + '  ' + [IO.Path]::GetFileName($_.Path)
    } | Set-Content "$output/SHA256SUMS.txt"
    Write-Host "Linux modules: $repo/$output"
} finally {
    foreach ($name in $saved.Keys) { [Environment]::SetEnvironmentVariable($name, $saved[$name], 'Process') }
    Pop-Location
}
