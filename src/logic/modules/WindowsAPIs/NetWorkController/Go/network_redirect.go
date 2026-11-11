package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"net/http"
	"strconv"
)

//export RedirectGo
func RedirectGo(
	port C.int,
	path *C.char,
	target *C.char,
	status C.int,
) C.int {
	goPath := C.GoString(path)
	goTarget := C.GoString(target)

	mux := http.NewServeMux()

	mux.HandleFunc(goPath, func(
		w http.ResponseWriter,
		r *http.Request,
	) {
		http.Redirect(
			w,
			r,
			goTarget,
			int(status),
		)
	})

	err := http.ListenAndServe(
		":"+strconv.Itoa(int(port)),
		mux,
	)

	if err != nil {
		return C.int(-1)
	}

	return C.int(0)
}
