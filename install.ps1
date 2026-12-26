# usage: install.ps1 [--repo OWNER/NAME] [--prefix DIR]
$ErrorActionPreference = 'Stop'
$repo = 'partnernetsoftware/cx'
$rest = @($args)
if ($rest.Count -ge 1 -and $rest[0] -ceq '--repo') {
    if ($rest.Count -lt 2) { throw 'install.ps1: --repo needs OWNER/NAME' }
    $repo = $rest[1]
    $rest = @($rest | Select-Object -Skip 2)
}
$dir = Join-Path ([IO.Path]::GetTempPath()) ('cx-install.' + [guid]::NewGuid().ToString('N'))
[void](New-Item -ItemType Directory -Path $dir)
try {
    # Only this user may write here.
    $acl = New-Object Security.AccessControl.DirectorySecurity
    $acl.SetAccessRuleProtection($true, $false)
    $me = [Security.Principal.WindowsIdentity]::GetCurrent().User
    $acl.AddAccessRule((New-Object Security.AccessControl.FileSystemAccessRule($me, 'FullControl', 'ContainerInherit, ObjectInherit', 'None', 'Allow')))
    Set-Acl -LiteralPath $dir -AclObject $acl
    foreach ($f in 'SHA256SUMS.txt', 'cx.com') {
        Invoke-WebRequest -Uri "https://github.com/$repo/releases/latest/download/$f" -OutFile (Join-Path $dir $f) -UseBasicParsing
    }
    $exe = Join-Path $dir 'cx.com'
    $want = @(Get-Content -LiteralPath (Join-Path $dir 'SHA256SUMS.txt') | Where-Object { $_ -cmatch '^[0-9a-f]{64} [ *]cx\.com$' })
    if ($want.Count -ne 1 -or $want[0].Substring(0, 64) -ne (Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash) {
        throw 'install.ps1: cx.com does not match SHA256SUMS.txt'
    }
    $sig = Get-AuthenticodeSignature -LiteralPath $exe
    if ($sig.Status -ne 'Valid' -or $sig.SignatureType -ne 'Authenticode' -or $null -eq $sig.TimeStamperCertificate -or
        ($sig.SignerCertificate.SubjectName.Decode('UseNewLines') -csplit '\r?\n') -cnotcontains 'O=PARTNERNET SOFTWARE PTY LTD') {
        throw "install.ps1: cx.com has no valid signature of its publisher: $($sig.Status)"
    }
    & $exe --install @rest
    if ($LASTEXITCODE -ne 0) { throw "install.ps1: cx.com --install failed: $LASTEXITCODE" }
} finally {
    Remove-Item -LiteralPath $dir -Recurse -Force -ErrorAction SilentlyContinue
}
