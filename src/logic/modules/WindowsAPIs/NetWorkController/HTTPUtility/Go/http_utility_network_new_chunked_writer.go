package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"net/http/httputil"
	"os"
)

//export NewChunkedWriter
func NewChunkedWriter(cMessage *C.char) C.int {
	message := C.GoString(cMessage)
	cw := httputil.NewChunkedWriter(os.Stdout)

	defer cw.Close()

	cw.Write([]byte(message))
	return C.int(0)
}
