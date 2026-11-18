package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"log"
	"os"
)

//export OpenFileAppend
func OpenFileAppend(cFileName *C.char, cContent *C.char) C.int {
	fileName := C.GoString(cFileName)
	content := C.GoString(cContent)
	f, err := os.OpenFile(fileName, os.O_APPEND|os.O_CREATE|os.O_WRONLY, 0644)
	if err != nil {
		log.Fatal(err)
	}

	if _, err := f.Write([]byte(content)); err != nil {
		f.Close()
		log.Fatal(err)
	}

	if err := f.Close(); err != nil {
		log.Fatal(err)
	}

	return C.int(0)
}
