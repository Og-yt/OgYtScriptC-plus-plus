package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"net/http"
	"unsafe"
)

func DetectContentTypeSelectSub(data *C.char, length C.int) *C.char {
	goBytes := C.GoBytes(unsafe.Pointer(data), length)
	contentType := http.DetectContentType(goBytes)

	return C.CString(contentType)
}

//export DetectContentTypeSelect
func DetectContentTypeSelect(data *C.char, length C.int) *C.char {
	if length < 0 || (data == nil && length > 0) {
		return nil
	}

	return DetectContentTypeSelectSub(data, length)
}
