package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"fmt"
	"os"
)

//export LookupEnv
func LookupEnv(ckey1 *C.char, ckey2 *C.char, cvalue1 *C.char, cvalue2 *C.char) C.int {
	key1 := C.GoString(ckey1)
	key2 := C.GoString(ckey2)
	value1 := C.GoString(cvalue1)
	value2 := C.GoString(cvalue2)

	show := func(key string) {
		val, ok := os.LookupEnv(key)

		if !ok {
			fmt.Printf("%s not set\n", key)
		} else {
			fmt.Printf("%s=%s\n", key, val)
		}
	}

	os.Setenv(key1, value1)
	os.Setenv(key2, value2)

	show("SOME_KEY")
	show("EMPTY_KEY")
	show("MISSING_KEY")

	return C.int(0)
}
