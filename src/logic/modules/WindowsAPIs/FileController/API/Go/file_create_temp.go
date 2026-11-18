package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"
	"os"
)

//export CreateTemp
func CreateTemp(cFileName *C.char, cContent *C.char) C.int {
	fileName := C.GoString(cFileName)
	content := C.GoString(cContent)
	f, err := os.CreateTemp("", fileName)
	if err != nil {
		log.Fatal(err)
	}
	defer os.Remove(f.Name())

	if _, err := f.Write([]byte(content)); err != nil {
		log.Fatal(err)
	}
	if err := f.Close(); err != nil {
		log.Fatal(err)
	}

	return C.int(0)
}
