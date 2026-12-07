# cx Windows installer — PARTNERNET SOFTWARE (https://partnernetsoftware.com/)
$ErrorActionPreference = 'Stop'

$Repo = if ($env:CX_RELEASE_REPO) { $env:CX_RELEASE_REPO } else { "partnernetsoftware/cx" }
$Version = if ($env:CX_VERSION) { $env:CX_VERSION } else { "latest" }
$InstallDir = if ($env:CX_INSTALL_DIR) { $env:CX_INSTALL_DIR } else { Join-Path $env:LOCALAPPDATA "cx\bin" }

$BaseUrl = if ($Version -eq "latest") {
    "https://github.com/$Repo/releases/latest/download"
} else {
    "https://github.com/$Repo/releases/download/$Version"
}

$TmpDir = Join-Path ([System.IO.Path]::GetTempPath()) ("cx-install-" + [guid]::NewGuid().ToString("N"))
New-Item -ItemType Directory -Force -Path $TmpDir | Out-Null

try {
    $SumsPath = Join-Path $TmpDir "SHA256SUMS.txt"
    try {
        Invoke-WebRequest -Uri "$BaseUrl/SHA256SUMS.txt" -OutFile $SumsPath -UseBasicParsing
    } catch {
        Write-Error "[cx] Release v0.2.0+ is not published on $Repo yet. For pre-0.2.0 builds see https://github.com/partnernetsoftware/unisacc/releases"
    }

    $BinPath = Join-Path $TmpDir "cx.com"
    Invoke-WebRequest -Uri "$BaseUrl/cx.com" -OutFile $BinPath -UseBasicParsing

    $Expected = (Get-Content $SumsPath | Where-Object { $_ -match '\bcx\.com$' } | Select-Object -First 1) -replace '\s+.*$', ''
    $Actual = (Get-FileHash -Path $BinPath -Algorithm SHA256).Hash.ToLowerInvariant()
    if ($Expected.ToLowerInvariant() -ne $Actual) {
        Write-Error "[cx] SHA-256 mismatch: expected $Expected, got $Actual"
    }

    New-Item -ItemType Directory -Force -Path $InstallDir | Out-Null
    Copy-Item -Force $BinPath (Join-Path $InstallDir "cx.com")
    Copy-Item -Force $BinPath (Join-Path $InstallDir "cx.exe")
    Write-Host "==> Installed cx to $InstallDir\cx.exe"
} finally {
    Remove-Item -Recurse -Force $TmpDir -ErrorAction SilentlyContinue
}
