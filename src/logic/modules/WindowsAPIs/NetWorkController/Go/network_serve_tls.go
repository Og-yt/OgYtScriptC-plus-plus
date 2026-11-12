package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"net/http"
	"os"
	"strconv"
)

//export ServeTLS
func ServeTLS(
	port C.int,
	route *C.char,
	root *C.char,
	fileName *C.char,
	certFile *C.char,
	keyFile *C.char,
) C.int {
	goRoute := C.GoString(route)
	goRoot := C.GoString(root)
	goFilename := C.GoString(fileName)

	fileSystem := os.DirFS(goRoot)
	mux := http.NewServeMux()

	mux.HandleFunc(goRoute, func(
		w http.ResponseWriter,
		r *http.Request,
	) {
		http.ServeFileFS(
			w,
			r,
			fileSystem,
			goFilename,
		)
	})

	err := http.ListenAndServeTLS(
		":" + strconv.Itoa(int(port)),
		C.GoString(certFile),
		C.GoString(keyFile),
		mux,
	)

	if err != nil {
		return C.int(-1)
	}

	return C.int(0)
}