$buildDir = Join-Path (Split-Path -Parent $PSScriptRoot) "build"

if (Test-Path $buildDir) {
  Remove-Item -Recurse -Force $buildDir
}
