param(
    [Parameter(Mandatory = $true)]
    [string]$Binary
)

$ErrorActionPreference = 'Stop'
if (-not (Test-Path -LiteralPath $Binary -PathType Leaf)) {
    throw "PE file not found: $Binary"
}

$dumpbin = Get-Command dumpbin -ErrorAction SilentlyContinue
if (-not $dumpbin) {
    throw 'dumpbin is required (run from an MSVC developer environment).'
}

$headers = (& $dumpbin.Source /headers (Resolve-Path -LiteralPath $Binary).Path 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) {
    throw "dumpbin failed for $Binary"
}

foreach ($flag in @('Dynamic base', 'High Entropy Virtual Addresses', 'NX compatible')) {
    if ($headers -notmatch [regex]::Escape($flag)) {
        throw "Missing PE hardening flag: $flag"
    }
}

$sectionFlagLines = [regex]::Matches(
    $headers,
    '(?im)^\s*(?<flags>[0-9A-F]{8})\s+flags\s*$'
)
if ($sectionFlagLines.Count -eq 0) {
    throw 'No PE section characteristic flags were parsed.'
}

$writeExecuteMask = [uint64]2684354560
foreach ($match in $sectionFlagLines) {
    $flags = [Convert]::ToUInt64($match.Groups['flags'].Value, 16)
    if (($flags -band $writeExecuteMask) -eq $writeExecuteMask) {
        throw "RWX PE section detected (0x$($match.Groups['flags'].Value))."
    }
}

Write-Output "PASS: PE ASLR, HighEntropyVA, NX and W^X checks for $Binary"
