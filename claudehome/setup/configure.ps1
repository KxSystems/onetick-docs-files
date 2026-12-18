# First-run setup: records this machine's paths in docs/environment.md and replaces the
# <OT_INSTALL_DIR>, <OMD_ROOT>, <WORK_DIR> placeholders in every text file of the workspace.
# Usage (from the workspace root):
#   powershell -ExecutionPolicy Bypass -File setup\configure.ps1 -OtInstallDir "C:/OMD/one_market_data/one_tick" [-OmdRoot "C:/OMD"] -WorkDir "C:/work/otq" [-LocalContext DEFAULT] [-RemoteContexts "CTX1,CTX2"]
# Safe to re-run only before the first replacement; afterwards edit docs/environment.md by hand.
param(
    [Parameter(Mandatory = $true)][string]$OtInstallDir,
    [string]$OmdRoot = "",
    [Parameter(Mandatory = $true)][string]$WorkDir,
    [string]$LocalContext = "DEFAULT",
    [string]$RemoteContexts = ""
)
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $PSScriptRoot
function Format-PathValue([string]$p) { return ($p.Trim().Trim('"') -replace '\\', '/').TrimEnd('/') }
# OMD root not given: fall back to the ONE_TICK_CONFIG env var (path to one_tick_config.txt)
$cfg = ""
if ($OmdRoot) { $cfg = (Format-PathValue $OmdRoot) + "/client_data/config/one_tick_config.txt" }
elseif ($env:ONE_TICK_CONFIG) {
    $cfg = Format-PathValue $env:ONE_TICK_CONFIG
    $OmdRoot = $cfg
    if ($cfg -match '^(.*)/client_data/config/[^/]+$') { $OmdRoot = $Matches[1] }
    Write-Output "OmdRoot not given; using ONE_TICK_CONFIG=$cfg"
} else { throw "Give -OmdRoot or set the ONE_TICK_CONFIG environment variable." }
$vals = [ordered]@{
    "<OT_INSTALL_DIR>"  = (Format-PathValue $OtInstallDir)
    "<OMD_ROOT>" = (Format-PathValue $OmdRoot)
    "<WORK_DIR>" = (Format-PathValue $WorkDir)
}
$utf8 = New-Object System.Text.UTF8Encoding $false
$envFile = Join-Path $root "docs\environment.md"
$skip = @((Join-Path $root "setup"), $envFile)
$ext = @(".md", ".txt", ".py", ".sh", ".ps1", ".otq", ".dash", ".ini", ".json", ".cfg", ".sql")

$changed = 0
Get-ChildItem -Path $root -Recurse -File | Where-Object {
    $f = $_.FullName
    ($ext -contains $_.Extension.ToLower()) -and -not ($skip | Where-Object { $f.StartsWith($_) })
} | ForEach-Object {
    $t = [System.IO.File]::ReadAllText($_.FullName, $utf8)
    $n = $t
    foreach ($k in $vals.Keys) { $n = $n.Replace($k, $vals[$k]) }
    if ($n -ne $t) { [System.IO.File]::WriteAllText($_.FullName, $n, $utf8); $changed++; Write-Output "updated: $($_.FullName.Substring($root.Length + 1))" }
}

# record values
$e = [System.IO.File]::ReadAllText($envFile, $utf8)
$e = $e.Replace("STATUS: NOT CONFIGURED", "STATUS: configured $(Get-Date -Format yyyy-MM-dd)")
$e = $e.Replace("OT_INSTALL_DIR_VALUE", $vals["<OT_INSTALL_DIR>"]).Replace("OMD_ROOT_VALUE", $vals["<OMD_ROOT>"]).Replace("WORK_DIR_VALUE", $vals["<WORK_DIR>"])
$e = $e.Replace("ONE_TICK_CONFIG_VALUE", $cfg)
$e = $e.Replace("LOCAL_CONTEXT_VALUE", $LocalContext)
if ($RemoteContexts) { $e = $e.Replace("REMOTE_CONTEXTS_VALUE", $RemoteContexts) } else { $e = $e.Replace("REMOTE_CONTEXTS_VALUE", "(none)") }
[System.IO.File]::WriteAllText($envFile, $e, $utf8)

if (-not (Test-Path $vals["<WORK_DIR>"])) { New-Item -ItemType Directory -Force $vals["<WORK_DIR>"] | Out-Null; Write-Output "created work dir: $($vals['<WORK_DIR>'])" }
Write-Output "done: $changed files updated; values recorded in docs\environment.md"
