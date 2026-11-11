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

//export ServeFileFSGo
func ServeFileFSGo(
	port C.int,
	route *C.char,
	root *C.char,
	filename *C.char,
) C.int {
	goRoute := C.GoString(route)
	goRoot := C.GoString(root)
	goFilename := C.GoString(filename)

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

	err := http.ListenAndServe(
		":" + strconv.Itoa(int(port)),
		mux,
	)

	if err != nil {
		return C.int(-1)
	}

	return C.int(0)
}