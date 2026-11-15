package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"io"
	"log"
	"net/http"
)

//export ListenAndServe
func ListenAndServe(pport *C.char, pmessage *C.char) C.int {
	port := C.GoString(pport)
	message := C.GoString(pmessage)
	handler := func(w http.ResponseWriter, req *http.Request) {
		io.WriteString(w, message+"\n")
	}

	http.HandleFunc("/"+message, handler)
	log.Fatal(http.ListenAndServe(":"+port, nil))

	return C.int(0)
}
