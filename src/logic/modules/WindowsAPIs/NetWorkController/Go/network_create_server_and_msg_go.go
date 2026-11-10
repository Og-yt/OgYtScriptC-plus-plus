package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"fmt"
	"net/http"
)

//export CreateServerAndMsgGo
func CreateServerAndMsgGo(path *C.char, msg *C.char) C.int {
	ppath := C.GoString(path)
	pmsg := C.GoString(msg)

	http.HandleFunc("/", func(w http.ResponseWriter, r *http.Request) {
		fmt.Fprint(w, pmsg)
	})
	http.ListenAndServe(ppath, nil)

	return 0
}