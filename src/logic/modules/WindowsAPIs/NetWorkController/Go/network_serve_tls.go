package main

import "C"
import (
	"net/http"
	"os"
	"strconv"
)

//export ServeTLS
func ServeTLS() {
	port C.int,
	route *C.char,
	root *C.char,
	fileName *C.char,
} C.int {
	goRoute := C.GoString(route)
	goRoot := C.GoString(root)
	goFilename := C.GoString(fileName)

	fileSystem := os.DirFs(goRoot)
	mux := http.NewServeMux()

	mux.http.HandleFunc(goRoute, func(
		w http.ResponseWriter,
		r *http.Request,
	) {
		http.ServeTLS(
			w,
			r,
			fileSystem,
			goFilename
		)
	})

	err := http.ListenAndServeTLS(
		":" + strconv.Itoa(int(port)),
		mux
	)

	if err != nil {
		return C.int(-1)
	}

	return C.int(0)
}