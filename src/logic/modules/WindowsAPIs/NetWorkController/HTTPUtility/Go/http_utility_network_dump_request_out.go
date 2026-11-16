package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"log"
	"net/http"
	"net/http/httputil"
	"strings"
)

//export DumpRequestOut
func DumpRequestOut(pmethod *C.char, pURL *C.char) C.int {
	method := C.GoString(pmethod)
	URL := C.GoString(pURL)
	const body = "Go is a general-purpose language designed with systems programming in mind."
	req, err := http.NewRequest(method, URL, strings.NewReader(body))
	if err != nil {
		log.Fatal(err)
	}

	dump, err := httputil.DumpRequestOut(req, true)
	if err != nil {
		log.Fatal(err)
	}

	fmt.Printf("%q", dump)
	return C.int(0)
}
