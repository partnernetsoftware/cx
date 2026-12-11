$ErrorActionPreference = 'Stop'
Invoke-WebRequest -Uri "https://github.com/partnernetsoftware/cx/releases/latest/download/cx.com" -OutFile "$env:TEMP\cx.com" -UseBasicParsing
& "$env:TEMP\cx.com" --install @args
