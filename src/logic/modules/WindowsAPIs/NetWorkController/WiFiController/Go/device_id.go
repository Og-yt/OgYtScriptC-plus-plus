package main

func DeviceId(deviceCode int32) string {
	switch deviceCode {
	case 0:
		return "eth0"
	case 1:
		return "en0"
	case 2:
		return "wl"
	case 3:
		return "ww"
	case 4:
		return "on"
	case 5:
		return "sn"
	case 6:
		return "pbussn"
	case 7:
		return "xMAC-Addr"
	default:
		panic("identification error.")
	}
}
