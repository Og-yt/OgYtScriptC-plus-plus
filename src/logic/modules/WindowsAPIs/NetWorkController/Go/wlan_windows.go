package main

import (
	"encoding/binary"
	"fmt"
	"runtime"
	"syscall"
	"unsafe"
)

const maxWiFiInterfaces = 1024

type wlanInterfaceInfo struct {
	guid        [16]byte
	description [256]uint16
	state       uint32
}

type wlanInterfaceInfoList struct {
	numberOfItems uint32
	index         uint32
	interfaces    [1]wlanInterfaceInfo
}

var (
	wlanAPI                = syscall.NewLazyDLL("wlanapi.dll")
	wlanOpenHandleProc     = wlanAPI.NewProc("WlanOpenHandle")
	wlanEnumInterfacesProc = wlanAPI.NewProc("WlanEnumInterfaces")
	wlanFreeMemoryProc     = wlanAPI.NewProc("WlanFreeMemory")
	wlanCloseHandleProc    = wlanAPI.NewProc("WlanCloseHandle")
)

func enumerateWiFiInterfaces() (_ []wifiInterfaceInfo, err error) {
	var negotiatedVersion uint32
	var clientHandle syscall.Handle

	result, _, _ := wlanOpenHandleProc.Call(
		2,
		0,
		uintptr(unsafe.Pointer(&negotiatedVersion)),
		uintptr(unsafe.Pointer(&clientHandle)),
	)
	runtime.KeepAlive(&negotiatedVersion)
	runtime.KeepAlive(&clientHandle)
	if result != 0 {
		return nil, fmt.Errorf("WlanOpenHandle failed with error %d", result)
	}

	defer func() {
		result, _, _ := wlanCloseHandleProc.Call(uintptr(clientHandle), 0)
		if result != 0 && err == nil {
			err = fmt.Errorf("WlanCloseHandle failed with error %d", result)
		}
	}()

	var list *wlanInterfaceInfoList
	result, _, _ = wlanEnumInterfacesProc.Call(
		uintptr(clientHandle),
		0,
		uintptr(unsafe.Pointer(&list)),
	)
	runtime.KeepAlive(&list)
	if result != 0 {
		return nil, fmt.Errorf("WlanEnumInterfaces failed with error %d", result)
	}
	if list == nil {
		return nil, fmt.Errorf("WlanEnumInterfaces returned an empty result")
	}

	defer wlanFreeMemoryProc.Call(uintptr(unsafe.Pointer(list)))
	if list.numberOfItems > maxWiFiInterfaces {
		return nil, fmt.Errorf("WlanEnumInterfaces returned too many interfaces: %d", list.numberOfItems)
	}

	items := unsafe.Slice(&list.interfaces[0], int(list.numberOfItems))
	interfaces := make([]wifiInterfaceInfo, 0, len(items))
	for _, item := range items {
		interfaces = append(interfaces, wifiInterfaceInfo{
			GUID:        formatInterfaceGUID(item.guid),
			Description: syscall.UTF16ToString(item.description[:]),
			State:       wlanInterfaceState(item.state),
		})
	}

	return interfaces, nil
}

func formatInterfaceGUID(guid [16]byte) string {
	return fmt.Sprintf(
		"%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x",
		binary.LittleEndian.Uint32(guid[0:4]),
		binary.LittleEndian.Uint16(guid[4:6]),
		binary.LittleEndian.Uint16(guid[6:8]),
		guid[8],
		guid[9],
		guid[10],
		guid[11],
		guid[12],
		guid[13],
		guid[14],
		guid[15],
	)
}

func wlanInterfaceState(state uint32) string {
	switch state {
	case 0:
		return "not_ready"
	case 1:
		return "connected"
	case 2:
		return "ad_hoc_network_formed"
	case 3:
		return "disconnecting"
	case 4:
		return "disconnected"
	case 5:
		return "associating"
	case 6:
		return "discovering"
	case 7:
		return "authenticating"
	default:
		return fmt.Sprintf("unknown(%d)", state)
	}
}
