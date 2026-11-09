package main

/*
#include <stdlib.h>
*/
import "C"

import "unsafe"

//export FreeNetworkResponse
func FreeNetworkResponse(data *C.uchar) {
	C.free(unsafe.Pointer(data))
}
