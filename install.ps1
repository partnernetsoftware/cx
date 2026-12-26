# usage: install.ps1 [--repo OWNER/NAME] [--prefix DIR]
# Puts the latest cx.com at DIR\bin\cx.exe. DIR is %USERPROFILE%\.local when not given. PATH is not changed.
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$opt = @{ '--repo' = 'partnernetsoftware/cx'; '--prefix' = "$env:USERPROFILE\.local" }
for ($i = 0; $i -lt $args.Count; $i += 2) {
    $value = if ($i + 1 -lt $args.Count) { [string]$args[$i + 1] }
    if (@('--repo', '--prefix') -cnotcontains $args[$i] -or -not $value -or $value.StartsWith('-')) {
        throw 'usage: install.ps1 [--repo OWNER/NAME] [--prefix DIR]'
    }
    $opt[$args[$i]] = $value
}
$repo = $opt['--repo']
if ($repo -cnotmatch '^[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+$') { throw 'install.ps1: --repo needs OWNER/NAME' }
$dir = [IO.Path]::Combine([IO.Path]::GetTempPath(), 'cx-install.' + [guid]::NewGuid().ToString('N'))
# Only the modules of PowerShell itself, until the end: with every module of the machine to look through, the first
# command of Windows PowerShell can take a minute.
$modules = $env:PSModulePath
try {
    $env:PSModulePath = [IO.Path]::Combine($PSHOME, 'Modules')
    $bin = Join-Path $ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($opt['--prefix']) 'bin'
    $dst = Join-Path $bin 'cx.exe'
    [void](New-Item -ItemType Directory -Path $dir)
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
    # The whole file or the old one: a checked copy beside it takes its name.
    $new = Join-Path $bin ('.cx.' + [guid]::NewGuid().ToString('N') + '.tmp')
    try {
        [void](New-Item -ItemType Directory -Path $bin -Force)
        [IO.File]::Copy($exe, $new)
        if ($want[0].Substring(0, 64) -ne (Get-FileHash -LiteralPath $new -Algorithm SHA256).Hash) { throw 'the copy differs' }
        if (Test-Path -LiteralPath $dst) {
            # Fails while the old one runs or is open.
            [IO.File]::Open($dst, 'Open', 'ReadWrite', 'None').Dispose()
            [IO.File]::Replace($new, $dst, [NullString]::Value)
        } else {
            [IO.File]::Move($new, $dst)
        }
    } catch {
        throw "install.ps1: cannot write $dst (is it in use?): $($_.Exception.Message)"
    } finally {
        Remove-Item -LiteralPath $new -Force -ErrorAction SilentlyContinue
    }
    $version = & $dst --version
    if ($LASTEXITCODE -ne 0) { throw "install.ps1: $dst --version failed: $LASTEXITCODE" }
    "INSTALLED $dst ($version)"
    if (($env:Path -split ';') -notcontains $bin) { "PATH is not changed. Add $bin to it to run cx by name." }
} finally {
    Remove-Item -LiteralPath $dir -Recurse -Force -ErrorAction SilentlyContinue
    $env:PSModulePath = $modules
}
