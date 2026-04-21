$ErrorActionPreference = "Stop"

$projectRoot = Split-Path -Parent $PSScriptRoot
$buildDir = Join-Path $projectRoot "build"
$gccDir = "C:\Users\achillesniu\AppData\Local\stm32cube\bundles\gnu-tools-for-stm32\14.3.1+st.2\bin"

$cc = Join-Path $gccDir "arm-none-eabi-gcc.exe"
$objcopy = Join-Path $gccDir "arm-none-eabi-objcopy.exe"
$size = Join-Path $gccDir "arm-none-eabi-size.exe"

$commonFlags = @(
  "-mcpu=cortex-m3",
  "-mthumb",
  "-DUSE_HAL_DRIVER",
  "-DSTM32F103xB",
  "-ICore/Inc",
  "-IDrivers/STM32F1xx_HAL_Driver/Inc",
  "-IDrivers/STM32F1xx_HAL_Driver/Inc/Legacy",
  "-IDrivers/CMSIS/Device/ST/STM32F1xx/Include",
  "-IDrivers/CMSIS/Include",
  "-Og",
  "-g3",
  "-Wall",
  "-ffunction-sections",
  "-fdata-sections"
)

$cSources = @(
  "Core/Src/main.c",
  "Core/Src/stm32f1xx_hal_msp.c",
  "Core/Src/stm32f1xx_it.c",
  "Core/Src/syscalls.c",
  "Core/Src/sysmem.c",
  "Core/Src/system_stm32f1xx.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_cortex.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_dma.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_exti.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_flash.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_flash_ex.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_gpio.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_gpio_ex.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_pwr.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_rcc.c",
  "Drivers/STM32F1xx_HAL_Driver/Src/stm32f1xx_hal_rcc_ex.c"
)

$asmSource = "Core/Startup/startup_stm32f103c8tx.s"

New-Item -ItemType Directory -Force -Path $buildDir | Out-Null

$objects = @()

foreach ($source in $cSources) {
  $sourcePath = Join-Path $projectRoot $source
  $objectPath = Join-Path $buildDir (($source -replace "[/\\]", "_") -replace "\.c$", ".o")
  & $cc @commonFlags "-c" $sourcePath "-o" $objectPath
  if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
  $objects += $objectPath
}

$asmObject = Join-Path $buildDir "startup_stm32f103c8tx.o"
& $cc "-mcpu=cortex-m3" "-mthumb" "-x" "assembler-with-cpp" "-g3" "-c" (Join-Path $projectRoot $asmSource) "-o" $asmObject
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
$objects += $asmObject

$elfPath = Join-Path $buildDir "LED.elf"
$binPath = Join-Path $buildDir "LED.bin"
$mapPath = Join-Path $buildDir "LED.map"
$linkerScript = Join-Path $projectRoot "STM32F103C8TX_FLASH.ld"

& $cc `
  "-mcpu=cortex-m3" `
  "-mthumb" `
  $objects `
  "-T$linkerScript" `
  "-Wl,--gc-sections" `
  "-Wl,-Map=$mapPath" `
  "--specs=nano.specs" `
  "--specs=nosys.specs" `
  "-o" `
  $elfPath
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $objcopy "-O" "binary" $elfPath $binPath
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $size $elfPath
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
