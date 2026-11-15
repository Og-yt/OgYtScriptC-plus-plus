package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"io"
	"log"
	"net/http"
	"net/http/httptest"
)

//export TestGoNewTLSServer
func TestGoNewTLSServer(pmessage *C.char) C.int {
	message := C.GoString(pmessage)

	ts := httptest.NewTLSServer(http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		fmt.Fprintln(w, message)
	}))
	defer ts.Close()

	client := ts.Client()
	res, err := client.Get(ts.URL)
	if err != nil {
		log.Fatal(err)
	}

	greeting, err := io.ReadAll(res.Body)
	res.Body.Close()
	if err != nil {
		log.Fatal(err)
	}

	fmt.Printf("%s", greeting)

	return 0
}
