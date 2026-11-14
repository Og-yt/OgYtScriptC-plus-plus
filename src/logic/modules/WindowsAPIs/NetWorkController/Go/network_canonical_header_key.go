package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"net/http"
	"unsafe"
)

func CanonicalHeaderKeyGoSub(rawKey *C.char) *C.char {
	keyStr := C.GoString(rawKey)
	canonicalStr := http.CanonicalHeaderKey(keyStr)

	return C.CString(canonicalStr)
}

//export CanonicalHeaderKeyGo
func CanonicalHeaderKeyGo(keyName *C.char) C.int {
	if keyName == nil {
		return 0
	}

	output := CanonicalHeaderKeyGoSub(keyName)
	defer C.free(unsafe.Pointer(output))

	println("Canonicalized via ", C.GoString(output))

	return 0
}
