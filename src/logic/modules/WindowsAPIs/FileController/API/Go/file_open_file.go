package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"
	"os"
)

//export OpenFile
func OpenFile(cFileName *C.char) C.int {
	fileName := C.GoString(cFileName)
	f, err := os.OpenFile(fileName, os.O_RDWR|os.O_CREATE, 0644)
	if err != nil {
		log.Fatal(err)
	}

	if err := f.Close(); err != nil {
		log.Fatal(err)
	}

	return C.int(0)
}
