$ErrorActionPreference = "Stop"
$utf8    = New-Object System.Text.UTF8Encoding($false, $true)
$utf8Bom = New-Object System.Text.UTF8Encoding($true)
$sjis    = [System.Text.Encoding]::GetEncoding(932)

Get-ChildItem -Path "$PSScriptRoot\Source\TeamProject\Public", "$PSScriptRoot\Source\TeamProject\Private" -Recurse -File -Include *.h,*.cpp,*.cs | ForEach-Object {
    $bytes = [System.IO.File]::ReadAllBytes($_.FullName)

    if ($bytes.Length -ge 2 -and (($bytes[0] -eq 0xFF -and $bytes[1] -eq 0xFE) -or ($bytes[0] -eq 0xFE -and $bytes[1] -eq 0xFF))) {
        Write-Host "SKIP (UTF-16): $($_.FullName)"
        return
    }

    try   { $text = $utf8.GetString($bytes) }
    catch { $text = $sjis.GetString($bytes) }

    if ($text.Contains([string][char]0xFFFD)) {
        Write-Host "BROKEN: $($_.FullName)"
        return
    }

    [System.IO.File]::WriteAllText($_.FullName, $text.TrimStart([char]0xFEFF), $utf8Bom)
    Write-Host "OK: $($_.FullName)"
}