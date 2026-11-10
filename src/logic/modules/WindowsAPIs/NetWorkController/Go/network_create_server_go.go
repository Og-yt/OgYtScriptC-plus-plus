package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"net/http"
)

//export CreateServerGo
func CreateServerGo(portNum *C.char) C.int {
	port := C.GoString(portNum)
	http.ListenAndServe(port, nil)

	return 0
}