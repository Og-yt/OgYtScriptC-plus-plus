package main

/*
#include <stdlib.h>
*/

import "C"

import (
	"net/http"
)

//export ServerPathRegisterGo
func ServerPathRegisterGo(path *C.char, message *C.char) C.int {
	ppath := C.GoString(path)
	pmessage := C.GoString(message)

	http.HandleFunc(ppath, func(w http.ResponseWriter, r *http.Request) {
		w.Write([]byte(pmessage))
	})

	return 0
}
