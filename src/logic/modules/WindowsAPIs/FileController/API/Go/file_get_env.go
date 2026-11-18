package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"os"
)

//export GetEnv
func GetEnv(ckey1 *C.char, ckey2 *C.char, cValue1 *C.char, cValue2 *C.char) C.int {
	key1 := C.GoString(ckey1)
	key2 := C.GoString(ckey2)
	value1 := C.GoString(cValue1)
	value2 := C.GoString(cValue2)

	os.Setenv(key1, value1)
	os.Setenv(key2, value2)
	fmt.Printf("%s lives in %s.\n", os.Getenv(key1), os.Getenv(key2))

	return C.int(0)
}
