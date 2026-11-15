package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"crypto/tls"
	"fmt"
	"net/http"
	"net/http/httptrace"
	"time"
)

//export WithClientTrace
func WithClientTrace(pmethod *C.char, pURL *C.char) C.int {
	method := C.GoString(pmethod)
	URL := C.GoString(pURL)
	req, err := http.NewRequest(method, URL, nil)
	if err != nil {
		panic(err)
	}

	var start time.Time
	trace := &httptrace.ClientTrace{
		GetConn: func(hostPort string) {
			fmt.Printf("[Trace] Attempting to get connection for: %s\n", hostPort)
		},
		GotConn: func(connInfo httptrace.GotConnInfo) {
			fmt.Printf("[Trace] Got connection (Reused: %v, WasIdle: %v)\n", connInfo.Reused, connInfo.WasIdle)
		},
		DNSStart: func(info httptrace.DNSStartInfo) {
			fmt.Printf("[Trace] DNS lookup starting for: %s\n", info.Host)
		},
		DNSDone: func(info httptrace.DNSDoneInfo) {
			fmt.Printf("[Trace] DNS lookup finished in %v\n", time.Since(start))
		},
		ConnectStart: func(network, addr string) {
			fmt.Printf("[Trace] TCP connection starting to %s (%s)\n", addr, network)
		},
		ConnectDone: func(network, addr string, err error) {
			if err != nil {
				fmt.Printf("[Trace] TCP connection failed: %v\n", err)
				return
			}

			fmt.Printf("[Trace] TCP connection established to %s\n", addr)
		},
		TLSHandshakeStart: func() {
			fmt.Printf("[Trace] TLS handshake starting...")
		},
		TLSHandshakeDone: func(cs tls.ConnectionState, err error) {
			if err != nil {
				fmt.Printf("[Trace] TLS handshake failed: %v\n", err)
				return
			}

			fmt.Printf("[Trace] TLS handshake completed successfully.")
		},
		WroteRequest: func(info httptrace.WroteRequestInfo) {
			fmt.Println("[Trace] Finished writing HTTP request to wire.")
		},
		GotFirstResponseByte: func() {
			fmt.Printf("[Trace] Received first response byte from server after %v\n", time.Since(start))
		},
	}

	start = time.Now()
	req = req.WithContext(httptrace.WithClientTrace(req.Context(), trace))

	client := &http.Client{}
	resp, err := client.Do(req)
	if err != nil {
		panic(err)
	}
	defer resp.Body.Close()
	fmt.Printf("\n[Result] Response Status: %s (Total time: %v)\n", resp.Status, time.Since(start))

	return C.int(0)
}
