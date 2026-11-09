package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"context"
	"encoding/json"
	"fmt"
	"io"
	"net"
	"net/http"
	"sync"
	"time"
	"unsafe"
)

type networkInterfaceInfo struct {
	Index        int      `json:"index"`
	Name         string   `json:"name"`
	HardwareAddr string   `json:"hardware_address"`
	Flags        string   `json:"flags"`
	IsUp         bool     `json:"is_up"`
	MTU          int      `json:"mtu"`
	Addresses    []string `json:"addresses"`
}

type wifiInterfaceInfo struct {
	GUID        string `json:"guid"`
	Description string `json:"description"`
	State       string `json:"state"`
}

var (
	mu       sync.Mutex
	listener net.Listener
)

func resolveHost(ctx context.Context, host string) ([]net.IPAddr, error) {
	return net.DefaultResolver.LookupIPAddr(ctx, host)
}

//export StartNetwork
func StartNetwork() C.int {
	mu.Lock()
	defer mu.Unlock()

	if listener != nil {
		return 0
	}

	l, err := net.Listen("tcp", ":8080")
	if err != nil {
		return -1
	}

	listener = l
	go serve(l)

	return 0
}

//export StopNetwork
func StopNetwork() C.int {
	mu.Lock()
	l := listener
	listener = nil
	mu.Unlock()

	if l == nil {
		return 0
	}

	if err := l.Close(); err != nil {
		return -1
	}

	return 0
}

func fetchHTTP(ctx context.Context, url string) ([]byte, error) {
	client := &http.Client{
		Timeout: 10 * time.Second,
	}

	req, err := http.NewRequestWithContext(ctx, http.MethodGet, url, nil)
	if err != nil {
		return nil, err
	}
	if req.URL.Scheme != "http" && req.URL.Scheme != "https" {
		return nil, fmt.Errorf("URL must use HTTP or HTTPS")
	}

	resp, err := client.Do(req)
	if err != nil {
		return nil, err
	}

	defer resp.Body.Close()

	if resp.StatusCode < 200 || resp.StatusCode >= 300 {
		return nil, fmt.Errorf("HTTP request returned status %s", resp.Status)
	}

	const maxResponseSize = 1 << 20
	body, err := io.ReadAll(io.LimitReader(resp.Body, maxResponseSize+1))
	if err != nil {
		return nil, err
	}

	if len(body) > maxResponseSize {
		return nil, fmt.Errorf("HTTP response exceeds %d bytes", maxResponseSize)
	}

	return body, nil
}

//export FetchHTTP
func FetchHTTP(url *C.char, outData **C.uchar, outLen *C.size_t) C.int {
	if url == nil || outData == nil || outLen == nil {
		return -1
	}

	*outData = nil
	*outLen = 0

	ctx, cancel := context.WithTimeout(context.Background(), 10*time.Second)
	defer cancel()

	body, err := fetchHTTP(ctx, C.GoString(url))
	if err != nil {
		return -1
	}

	if len(body) > 0 {
		*outData = (*C.uchar)(C.CBytes(body))
		if *outData == nil {
			return -1
		}
	}
	*outLen = C.size_t(len(body))

	return 0
}

//export FreeNetworkResponse
func FreeNetworkResponse(data *C.uchar) {
	C.free(unsafe.Pointer(data))
}

func writeJSONResponse(value interface{}, outData **C.uchar, outLen *C.size_t) C.int {
	if outData == nil || outLen == nil {
		return -1
	}

	*outData = nil
	*outLen = 0

	body, err := json.MarshalIndent(value, "", "  ")
	if err != nil {
		return -1
	}

	body = append(body, '\n')
	response := C.CBytes(body)
	if response == nil {
		return -1
	}

	*outData = (*C.uchar)(response)
	*outLen = C.size_t(len(body))
	return 0
}

//export GetNetworkInterfaces
func GetNetworkInterfaces(outData **C.uchar, outLen *C.size_t) C.int {
	if outData == nil || outLen == nil {
		return -1
	}
	*outData = nil
	*outLen = 0

	interfaces, err := net.Interfaces()
	if err != nil {
		return -1
	}

	result := make([]networkInterfaceInfo, 0, len(interfaces))
	for _, iface := range interfaces {
		addresses, err := iface.Addrs()
		if err != nil {
			return -1
		}

		addressStrings := make([]string, 0, len(addresses))
		for _, address := range addresses {
			addressStrings = append(addressStrings, address.String())
		}

		result = append(result, networkInterfaceInfo{
			Index:        iface.Index,
			Name:         iface.Name,
			HardwareAddr: iface.HardwareAddr.String(),
			Flags:        iface.Flags.String(),
			IsUp:         iface.Flags&net.FlagUp != 0,
			MTU:          iface.MTU,
			Addresses:    addressStrings,
		})
	}

	return writeJSONResponse(result, outData, outLen)
}

//export GetWiFiInterfaces
func GetWiFiInterfaces(outData **C.uchar, outLen *C.size_t) C.int {
	if outData == nil || outLen == nil {
		return -1
	}
	*outData = nil
	*outLen = 0

	interfaces, err := enumerateWiFiInterfaces()
	if err != nil {
		return -1
	}

	return writeJSONResponse(interfaces, outData, outLen)
}

//export GetRequest
func GetRequest(url *C.char) C.int {
	if url == nil {
		return -1
	}

	resp, err := http.Get(C.GoString(url))
	if err != nil {
		return -1
	}
	defer resp.Body.Close()

	body, err := io.ReadAll(resp.Body)
	if err != nil {
		return -1
	}
	fmt.Println(string(body))
	return 0
}

func serve(l net.Listener) {
	for {
		conn, err := l.Accept()
		if err != nil {
			return
		}

		go handle(conn)
	}
}

func handle(conn net.Conn) {
	defer conn.Close()
	buf := make([]byte, 1024)
	n, err := conn.Read(buf)

	if err == nil {
		println(string(buf[:n]))
	}
}

func main() {}
