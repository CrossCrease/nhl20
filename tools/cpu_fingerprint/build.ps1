# Builds cpu_fingerprint.exe next to this script: clang, AVX1 (the PS4 CPU level), static C runtime
# so it starts on PCs without the Visual C++ redistributable.
$ErrorActionPreference = 'Stop'
$clang = Join-Path $env:ProgramFiles 'LLVM\bin\clang.exe'
& $clang -O2 -mavx -fms-runtime-lib=static -o (Join-Path $PSScriptRoot 'cpu_fingerprint.exe') (Join-Path $PSScriptRoot 'cpu_fingerprint.c')
if ($LASTEXITCODE -ne 0) { throw "clang failed with exit code $LASTEXITCODE" }
