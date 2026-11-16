package main

/*
#include <stdlib.h>
#include <stdio.h>

// A helper function to print the C-level environment variable
static inline void print_c_env(const char* name) {
    char* val = getenv(name);
    if (val != NULL) {
        printf("C-side %s = %s\n", name, val);
    } else {
        printf("C-side %s is not set\n", name);
    }
}
*/
import "C"
import (
	"fmt"
	"os"
)

//export ProcessEnv
func ProcessEnv(cKey *C.char, cValue *C.char) C.int {
	if cKey == nil || cValue == nil {
		return 1
	}

	key := C.GoString(cKey)
	value := C.GoString(cValue)
	if err := os.Setenv(key, value); err != nil {
		return 1
	}

	C.print_c_env(cKey)
	cVal := C.getenv(cKey)
	if cVal != nil {
		fmt.Printf("Go-side retrieved via C.getenv: %s\n", C.GoString(cVal))
	}

	return C.int(0)
}
