package main

import "C"

import (
	"net"
	"sync"
)

var (
	mu       sync.Mutex
	listener net.Listener
)

/* export StartNetwork */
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

/* export StopNetwork */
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
