$ErrorActionPreference = 'Stop'
$cache = Join-Path $env:TEMP 'lab2gtest'
$gtest = Join-Path $cache 'googletest-1.15.2/googletest'
if (!(Test-Path "$gtest/src/gtest-all.cc")) {
    $zip = "$cache.zip"
    Invoke-WebRequest 'https://codeload.github.com/google/googletest/zip/refs/tags/v1.15.2' -OutFile $zip
    if ((Get-FileHash $zip).Hash -ne 'F179EC217F9B3B3F3C6E8B02D3E7EDA997B49E4CE26D6B235C9053BEC9C0BF9F') {
        throw 'Google Test checksum mismatch'
    }
    Expand-Archive $zip -DestinationPath $cache -Force
}
$exe = Join-Path $PSScriptRoot 'tests.exe'
g++ -std=c++17 -Wall -Wextra -pedantic "-I$gtest/include" "-I$gtest" "$PSScriptRoot/tests.cpp" "$gtest/src/gtest-all.cc" "$gtest/src/gtest_main.cc" -o $exe
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
& $exe
exit $LASTEXITCODE
