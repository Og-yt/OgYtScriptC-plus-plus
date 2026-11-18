package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"os"
)

//export ExpandEnv
func ExpandEnv(ckey1 *C.char, cvalue1 *C.char, ckey2 *C.char, cvalue2 *C.char) C.int {
	key1 := C.GoString(ckey1)
	key2 := C.GoString(ckey2)
	value1 := C.GoString(cvalue1)
	value2 := C.GoString(cvalue2)

	os.Setenv(key1, value1)
	os.Setenv(key2, value2)

	return C.int(0)
}
