# Run the pinned AI runtime on Windows using the same CLI as Debian.
$ErrorActionPreference = 'Stop'
if (Get-Command py -ErrorAction SilentlyContinue) {
    & py -3 (Join-Path $PSScriptRoot 'runtime.py') @args
} else {
    & python (Join-Path $PSScriptRoot 'runtime.py') @args
}
exit $LASTEXITCODE
