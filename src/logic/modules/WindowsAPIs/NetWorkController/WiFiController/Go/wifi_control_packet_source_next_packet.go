package main

/*
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum
{
	STATUS_OK = 0,
	STATUS_ERR_NULL = 1,
	STATUS_ERR_OVERFLOW = 2,
};


static int build_greeting(const char* name, int count, char* out_buf, size_t out_cap)
{
	if (name == NULL || out_buf == NULL || out_cap == 0)
	{
		return STATUS_ERR_NULL;
	}

	int needed = snprintf(NULL, 0, "Hello, %s (#%d)!", name, count);
	if (needed < 0)
	{
		return STATUS_ERR_OVERFLOW;
	}

	if ((size_t)needed + 1 > out_cap)
	{
		return STATUS_ERR_OVERFLOW;
	}

	snprintf(out_buf, out_cap, "Hello, %s (#%d)!", name, count);
	return STATUS_OK;
}

static long long compute_sum(const int* data, size_t len)
{
	if (data == NULL || len == 0)
	{
		return 0;
	}
	long long total = 0;
	for (size_t i = 0; i < len; i++)
	{
		total += (long long)data[i];
	}

	return total;
}
*/
import "C"
import (
	"errors"
	"fmt"
	"unsafe"
)

var (
	ErrCgoNull     = errors.New("cgo: null pointer or invalid buffer size")
	ErrCgoOverflow = errors.New("cgo: buffer too small or formatting overflow")
)

func FormatGreeting(name string, count int, maxLen int) (string, error) {
	if maxLen <= 0 {
		return "", ErrCgoOverflow
	}

	cName := C.CString(name)
	defer C.free(unsafe.Pointer(cName))

	outBuf := (*C.char)(C.malloc(C.size_t(maxLen)))
	if outBuf == nil {
		return "", errors.New("cgo: C.malloc failed")
	}
	defer C.free(unsafe.Pointer(outBuf))

	rc := C.build_greeting(cName, C.int(count), outBuf, C.size_t(maxLen))
	switch rc {
	case C.STATUS_OK:
		return C.GoString(outBuf), nil
	case C.STATUS_ERR_NULL:
		return "", ErrCgoNull
	case C.STATUS_ERR_OVERFLOW:
		return "", ErrCgoOverflow
	default:
		return "", fmt.Errorf("cgo: unexpected status code %d", rc)
	}
}

func SumInts(nums []int32) int64 {
	if len(nums) == 0 {
		return 0
	}

	cPtr := (*C.int)(unsafe.Pointer(&nums[0]))
	total := C.compute_sum(cPtr, C.size_t(len(nums)))

	return int64(total)
}

//export PacketSourceNextPacket
func PacketSourceNextPacket(cName *C.char, cCount1 C.int, cCount2 C.int, cMaxLen1 C.int, cMaxLen2 C.int) C.int {
	name := C.GoString(cName)
	count1 := int(cCount1)
	count2 := int(cCount2)
	maxLen1 := int(cMaxLen1)
	maxLen2 := int(cMaxLen2)

	greeating, err := FormatGreeting(name, count1, maxLen1)
	if err != nil {
		fmt.Println("Error: ", err)
		return C.int(-1)
	}
	fmt.Println(greeating)

	if _, err := FormatGreeting(name, count2, maxLen2); err != nil {
		fmt.Println("Expected overflow error: ", err)
	}

	values := []int32{10, 20, 30, 40}
	fmt.Println("Sum:", SumInts(values))

	return C.int(0)
}
