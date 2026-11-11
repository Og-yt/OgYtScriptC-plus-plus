package main

/*
#include <stdlib.h>
*/
import "C"

import (
	"fmt"
	"net/http"
)

func oldPageHandler(w http.ResponseWriter, r *http.Request, purl *C.char) C.int {
	_, url := C.GoString(purl)
	http.Redirect(w, r, url, http.StatusSeeOther)

	return 0
}

func newPageHandler(w http.ResponseWriter, r *http.Request) {
	fmt.Println(w, "Welcome to the new page!")
}

//export RedirectGo
func RedirectGo(w http.ResponseWriter, r *http.Request, url *C.char, code C.int) C.int {
	return 0
}
