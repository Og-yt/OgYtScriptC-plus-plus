$env:GOOS = "windows"
$env:GOARCH = "arm64"
$env:CGO_ENABLED = "1"
$env:GO111MODULE = "off"
$env:CC = "C:\msys64\ucrt64\llvm-mingw-20261104-ucrt-aarch64\bin\aarch64-w64-mingw32-gcc.exe"

& $env:CC -dumpmachine
Set-Location "C:\MyProject\OgYtScriptC++\src\logic\modules\WindowsAPIs\NetWorkController\Go"
go build -buildmode=c-shared -o gonetwork.dll network_dns.go network_http.go network_interfaces.go network_lookup_addr.go network_lookup_cname.go network_lookup_host.go network_lookup_port.go network_lookup_txt.go network_response.go network_server.go network.go wlan_windows.go network_create_server_go.go network_redirect.go network_serve_file_fs.go network_serve_tls.go network_canonical_header_key.go