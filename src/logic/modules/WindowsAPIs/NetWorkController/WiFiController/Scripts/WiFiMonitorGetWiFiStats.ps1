Get-NetAdapter -Pysical |
    Where-Object {
        $_.NdisPhysicalMedium -eq 9 -and
        $_.Status -eq "Up"
    } |
    Select-Object -First 1 |
    ForEach-Object {
        $stats = $_ | Get-NetAdapterStatistics

        [PSCustomObject]@{
            Name = $_.Name
            Received = $stats.ReceivedBytes
            Sent = $stats.SentBytes
        }
    } |
    ConvertTo-Json -Compress