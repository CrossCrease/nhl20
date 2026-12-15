# Builds and runs gen_rcp_tables.exe, which checks the RCPPS/RSQRTPS model against this CPU for
# every 32-bit input and, if it matches, writes src\core\rcp_reference_tables.h.
$ErrorActionPreference = 'Stop'
$clang = Join-Path $env:ProgramFiles 'LLVM\bin\clang.exe'
$exe = Join-Path $PSScriptRoot 'gen_rcp_tables.exe'
& $clang -O2 -mavx -fms-runtime-lib=static -o $exe (Join-Path $PSScriptRoot 'gen_rcp_tables.c')
if ($LASTEXITCODE -ne 0) { throw "clang failed with exit code $LASTEXITCODE" }
& $exe (Join-Path $PSScriptRoot '..\..\src\core\rcp_reference_tables.h')
if ($LASTEXITCODE -ne 0) { throw "the model does not match this CPU; header not written" }
