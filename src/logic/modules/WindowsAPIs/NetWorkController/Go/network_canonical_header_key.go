package main

/*
#include <stdlib.h>
*/
import "C"

//export CanonicalHeaderKey
func CanonicalHeaderKey(s *C.char) C.int {
	return 0
}
