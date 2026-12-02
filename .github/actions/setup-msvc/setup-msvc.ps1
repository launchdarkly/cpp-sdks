<#
.SYNOPSIS
Sets up the MSVC developer environment for the steps that follow in a GitHub Actions job.

.DESCRIPTION
This script finds the newest Visual Studio installation that has the C++ build tools.
It runs vcvarsall.bat for the given architecture, and it compares the environment
before and after. It writes each variable that vcvarsall.bat added or changed to
the GITHUB_ENV file, so that the next steps in the job get the same environment.

.PARAMETER Arch
The architecture argument for vcvarsall.bat, for example x64 or x86.
#>
param(
    [string]$Arch = 'x64'
)

$ErrorActionPreference = 'Stop'

# vswhere.exe is installed with Visual Studio. It is always at this path.
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) {
    throw "vswhere.exe was not found at $vswhere."
}

$installPath = & $vswhere -latest -products * `
    -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 `
    -property installationPath
if (-not $installPath) {
    throw 'No Visual Studio installation with the C++ build tools was found.'
}

$vcvarsall = Join-Path $installPath 'VC\Auxiliary\Build\vcvarsall.bat'
if (-not (Test-Path $vcvarsall)) {
    throw "vcvarsall.bat was not found at $vcvarsall."
}
Write-Host "Using $vcvarsall $Arch"

# Record the environment before vcvarsall.bat runs.
$before = @{}
Get-ChildItem env: | ForEach-Object { $before[$_.Name] = $_.Value }

# Run vcvarsall.bat, then print the environment. The marker line separates the
# output of vcvarsall.bat from the output of the set command.
$marker = '__SETUP_MSVC_ENVIRONMENT__'
$output = cmd /c "call `"$vcvarsall`" $Arch && echo $marker && set"
if ($LASTEXITCODE -ne 0) {
    throw "vcvarsall.bat $Arch failed with exit code $LASTEXITCODE."
}

# cmd keeps the space before && in the echo output, so compare trimmed lines.
$markerIndex = -1
for ($i = 0; $i -lt $output.Count; $i++) {
    if ($output[$i].Trim() -eq $marker) {
        $markerIndex = $i
        break
    }
}
if ($markerIndex -lt 0) {
    throw "vcvarsall.bat $Arch did not complete."
}

# vcvarsall.bat can report an error and still exit with code 0.
$errors = $output[0..$markerIndex] | Where-Object { $_ -match '^\[ERROR' }
if ($errors) {
    $errors | ForEach-Object { Write-Host $_ }
    throw "vcvarsall.bat $Arch reported an error."
}

# Export each variable that vcvarsall.bat added or changed.
$count = 0
foreach ($line in $output[($markerIndex + 1)..($output.Count - 1)]) {
    $name, $value = $line -split '=', 2
    if (-not $name -or $null -eq $value) {
        continue
    }
    if ($before[$name] -ne $value) {
        "$name=$value" | Out-File -FilePath $env:GITHUB_ENV -Append -Encoding utf8
        $count++
    }
}
Write-Host "Exported $count environment variables."
