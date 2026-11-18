$ErrorActionPreference = "Stop"

$adapter = Get-NetAdapter -Physical |
    Where-Object {
        $_.NdisPhysicalMedium -eq 9 -and
        $_.Status -eq "Up"
    } | Select-Object -First 1

if ($null -eq $adapter) {
    throw "No active physical Wi-Fi adapter found."
}

$stats = Get-NetAdapterStatistics -Name $adapter.Name
[PSCustomObject]@{
    Name = $adapter.Name
    Received = [uint64]$stats.ReceivedBytes
    Sent = [uint64]$stats.SentBytes
} | ConvertTo-Json -Compress