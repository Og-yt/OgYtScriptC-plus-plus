package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"log"
	"net/http"
)

//export Hijacker
func Hijacker(cPort *C.char) C.int {
	port := C.GoString(cPort)
	http.HandleFunc(port, func(w http.ResponseWriter, r *http.Request) {
		hj, ok := w.(http.Hijacker)
		if !ok {
			http.Error(w, "webserver doesn't support hijacking", http.StatusInternalServerError)
			return
		}

		conn, bufrw, err := hj.Hijack()
		if err != nil {
			http.Error(w, err.Error(), http.StatusInternalServerError)
			return
		}

		defer conn.Close()
		bufrw.WriteString("Now we're speaking raw TCP. Say hi:")
		bufrw.Flush()
		s, err := bufrw.ReadString('\n')
		if err != nil {
			log.Printf("err reading string: %v", err)
			return
		}

		fmt.Fprintf(bufrw, "You said: %q\nBye.\n", s)
		bufrw.Flush()
	})

	return C.int(0)
}
