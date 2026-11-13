package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"context"
	"net"
	"strings"
	"time"
)

//export ResolveHost
func ResolveHost(
	hostname *C.char,
	timeoutMs C.int,
) *C.char {
	if hostname == nil || timeoutMs <= 0 {
		return nil
	}

	ctx, cancel := context.WithTimeout(
		context.Background(),
		time.Duration(timeoutMs)*time.Millisecond,
	)
	defer cancel()

	addresses, err := net.DefaultResolver.LookupHost(
		ctx,
		C.GoString(hostname),
	)

	if err != nil {
		return nil
	}

	return C.CString(strings.Join(addresses, ","))
}

func main() {}
