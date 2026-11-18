package main

/*
#include <stdlib.h>
*/
import "C"
import (
	"os"
	"time"
)

//export Chtimes
func Chtimes(cFileName *C.char, cy1 C.int, cmh1 C.int, cd1 C.int, ch1 C.int, cm1 C.int, cs1 C.int, cns1 C.int, cy2 C.int, cmh2 C.int, cd2 C.int, ch2 C.int, cm2 C.int, cs2 C.int, cns2 C.int) C.int {
	fileName := C.GoString(cFileName)
	y1 := int(cy1)
	y2 := int(cy2)
	mh1 := time.Month(int(cmh1))
	mh2 := time.Month(int(cmh2))
	d1 := int(cd1)
	d2 := int(cd2)
	h1 := int(ch1)
	h2 := int(ch2)
	m1 := int(cm1)
	m2 := int(cm2)
	s1 := int(cs1)
	s2 := int(cs2)
	ns1 := int(cns1)
	ns2 := int(cns2)

	mtime := time.Date(y1, mh1, d1, h1, m1, s1, ns1, time.UTC)
	atime := time.Date(y2, mh2, d2, h2, m2, s2, ns2, time.UTC)
	if err := os.Chtimes(fileName, atime, mtime); err != nil {
		return C.int(-1)
	}

	return C.int(0)
}
