
    Param(
        [string]$ExePath = ".\Release\index_demo.exe"
    )
    Write-Host "Running smoke test against $ExePath"
    if (!(Test-Path $ExePath)) {
        Write-Error "Executable not found. Build Release first."
        exit 1
    }
    $commands = @"
INDEX UPPER(LAST) LASTNAME students.cdx
ORDER LASTNAME
SEEK SMITH
TAGS
STATUS
QUIT
"@
    $tmp = New-TemporaryFile
    $commands | Out-File -FilePath $tmp -Encoding ascii
    & $ExePath < $tmp
    Remove-Item $tmp
