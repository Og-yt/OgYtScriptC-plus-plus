package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"io"
	"net/http"
	"net/http/httptest"
)

//export ResponseRecorder
func ResponseRecorder(pmethod *C.char, PURL *C.char, PcontentType *C.char) C.int {
	method := C.GoString(pmethod)
	URL := C.GoString(PURL)
	contentType := C.GoString(PcontentType)
	handler := func(w http.ResponseWriter, r *http.Request) {
		io.WriteString(w, "<html><body>Hello World!</body></html>")
	}

	req := httptest.NewRequest(method, URL, nil)
	w := httptest.NewRecorder()
	handler(w, req)

	resp := w.Result()
	body, _ := io.ReadAll(resp.Body)

	fmt.Println(resp.StatusCode)
	fmt.Println(resp.Header.Get(contentType))
	fmt.Println(string(body))

	return C.int(0)
}
