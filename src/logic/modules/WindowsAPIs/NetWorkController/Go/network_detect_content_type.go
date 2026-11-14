package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"net/http"
	"unsafe"
)

func DetectContentTypeSub(data *C.char, length C.int) *C.char {
	goBytes := C.GoBytes(unsafe.Pointer(data), length)
	contentType := http.DetectContentType(goBytes)

	return C.CString(contentType)
}

//export DetectContentType
func DetectContentType() {
	sampleData := []byte{0xFF, 0xD8, 0xFF, 0xE0, 0x00, 0x10, 0x4A, 0x46, 0x49, 0x46}
	cData := (*C.char)(unsafe.Pointer(&sampleData[0]))
	cOutput := DetectContentTypeSub(cData, C.int(len(sampleData)))

	defer C.free(unsafe.Pointer(&cOutput))
	println("Detected Content-Type via: ", C.GoString(cOutput))
}
