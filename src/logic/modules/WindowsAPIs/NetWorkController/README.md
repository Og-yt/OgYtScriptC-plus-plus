# OgYtScriptC++ NetworkAPIs

## Network interface queries

Import the `NET` module and use these read-only commands to list network
interfaces and Wi-Fi interface state:

```cpp
import "NET";

GetNetworkInterfaces();
GetWiFiInterfaces();
```

Both commands append JSON results to the output. `GetNetworkInterfaces`
includes interface names, up/down state, flags, MTU, hardware addresses, and IP addresses.
`GetWiFiInterfaces` uses the Windows WLAN API to report Wi-Fi interface GUIDs,
descriptions, and connection states. Neither command changes system settings.

## Wi-Fi traffic statistics

Call `GetWiFiStats()` to append the received and sent byte counters for the
first active physical Wi-Fi adapter:

```cpp
import "NET";

GetWiFiStats();
```

## Content type detection

Pass a string variable and its byte length to `DetectContentTypeSelect`. The
detected MIME type is added to the output:

```cpp
string sampleData = "GIF89a";
int sampleLength = 6;
DetectContentTypeSelect(sampleData, sampleLength);
```

The length must not exceed the string's byte size.

Rebuild the Go DLL after changing its exports from the repository root:

```powershell
mingw32-make network
```

### Build Command
```powershell
$env:CGO_ENABLED = "1"
```

```powershell
$env:GOOS = "windows"
$env:GOARCH = "arm64"
$env:CGO_ENABLED = "1"
$env:GO111MODULE = "on"
$env:CC = "C:\msys64\ucrt64\llvm-mingw-20261104-ucrt-aarch64\bin\aarch64-w64-mingw32-gcc.exe"

& $env:CC -dumpmachine
Set-Location "C:\MyProject\OgYtScriptC++\src\logic\modules\WindowsAPIs\NetWorkController\Go"
go build -trimpath -buildmode=c-shared -o gonetwork.dll network_dns.go network_http.go network_interfaces.go network_lookup_addr.go network_lookup_cname.go network_lookup_host.go network_lookup_port.go network_lookup_txt.go network_response.go network_server.go network.go wlan_windows.go network_create_server_go.go network_redirect.go network_serve_file_fs.go network_serve_tls.go network_detect_content_type.go network_detect_content_type_select.go network_listen_serve.go network_hijacker.go network_server_shutdown.go
```

### Wi-Fi packet monitor (Windows ARM64)

The Wi-Fi packet monitor's vendored `gopacket/pcap` files are stored under
`%LOCALAPPDATA%\OgYtScriptC++\NetWorkController\vendor`. The build script
creates this cache if needed and links it into the module directory. It forces
module mode even if `GO111MODULE=off` is set. Run it from this directory:

```powershell
.\WiFiController\Go\build-arm64.cmd
```

Running the DLL requires an Npcap installation that provides a `wpcap.dll`
compatible with the target architecture. An alternate output path can be
passed as the first argument to the build script.
