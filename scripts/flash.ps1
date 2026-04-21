$ErrorActionPreference = "Stop"

$projectRoot = Split-Path -Parent $PSScriptRoot
$elfPath = Join-Path $projectRoot "build\LED.elf"
$programmer = "C:\Users\achillesniu\AppData\Local\stm32cube\bundles\programmer\2.22.0+st.1\bin\STM32_Programmer_CLI.exe"

if (-not (Test-Path $elfPath)) {
  Write-Error "ELF file not found. Build the project first."
}

& $programmer "-c" "port=SWD" "-w" $elfPath "-v" "-rst"
exit $LASTEXITCODE
