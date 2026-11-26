param(
  [string]$OutFile = 'NativeMicReverb.exe'
)

$ErrorActionPreference = 'Stop'

$csc = 'C:\Windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe'
$source = Join-Path $PSScriptRoot 'NativeMicReverb.cs'
$out = Join-Path $PSScriptRoot $OutFile

& $csc /nologo /target:winexe /platform:x64 /unsafe /optimize+ `
  /reference:System.Windows.Forms.dll `
  /reference:System.Drawing.dll `
  /out:$out `
  $source

if ($LASTEXITCODE -ne 0) {
  throw "csc failed with exit code $LASTEXITCODE"
}

Write-Host "Built $out"
