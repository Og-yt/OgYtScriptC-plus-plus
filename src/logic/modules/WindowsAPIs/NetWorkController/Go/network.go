package main

import (
	"fmt"
	"net"
)

func handle(conn net.Conn) {
	defer conn.Close()

	buf := make([]byte, 1024)
	n, err := conn.Read(buf)

	if err == nil {
		fmt.Println(string(buf[:n]))
	}
}

func main() {
	listener, _ := net.Listen("tcp", ":8080")

	for {
		conn, err := listener.Accept()

		if err != nil {
			continue
		}

		go handle(conn)
	}
}
