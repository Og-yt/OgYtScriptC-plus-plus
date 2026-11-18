package main

/*
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

static void read_from_c_fd(int fd) {
    char buf[128];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n > 0) {
        buf[n] = '\0';
        printf("C Function received data via fd: %s\n", buf);
    } else {
        printf("C Function failed to read from fd.\n");
    }
}
*/
import "C"
import (
	"fmt"
	"log"
	"os"
)

//export OpenInRoot
func OpenInRoot(cRootPath *C.char, cFileName *C.char, cContent *C.char) C.int {
	rootPath := C.GoString(cRootPath)
	fileName := C.GoString(cFileName)
	content := C.GoString(cContent)

	if err := os.MkdirAll(rootPath, 0755); err != nil {
		log.Fatal(err)
	}
	if err := os.WriteFile(rootPath+"/"+fileName, []byte(content), 0644); err != nil {
		log.Fatal(err)
	}

	file, err := os.OpenInRoot(rootPath, fileName)
	if err != nil {
		log.Fatal("Security violation or file not found: %v", err)
	}
	defer file.Close()

	fd := file.Fd()
	fmt.Printf("Extracted file descriptor: %d\n", fd)

	C.read_from_c_fd(C.int(fd))

	return C.int(0)
}
