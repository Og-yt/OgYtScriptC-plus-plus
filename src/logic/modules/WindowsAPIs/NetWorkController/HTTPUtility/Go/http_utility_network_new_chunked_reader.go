package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"bytes"
	"io"
	"net/http/httputil"
	"unsafe"
)

//export NewChunkedReader
func NewChunkedReader(cData *C.char, cLength C.int, cOutLen *C.int) *C.char {
	if cOutLen == nil {
		return nil
	}
	*cOutLen = 0
	if cLength < 0 || (cData == nil && cLength > 0) {
		return nil
	}

	data := C.GoBytes(unsafe.Pointer(cData), cLength)
	bufReader := bytes.NewReader(data)
	chunkedReader := httputil.NewChunkedReader(bufReader)
	decoded, err := io.ReadAll(chunkedReader)
	if err != nil {
		return nil
	}

	outLen := len(decoded)
	if outLen == 0 {
		return nil
	}

	cOutPtrMalloc := C.malloc(C.size_t(outLen))
	if cOutPtrMalloc == nil {
		return nil
	}

	destSlice := unsafe.Slice((*byte)(cOutPtrMalloc), outLen)
	copy(destSlice, decoded)
	*cOutLen = C.int(outLen)

	return (*C.char)(cOutPtrMalloc)
}
