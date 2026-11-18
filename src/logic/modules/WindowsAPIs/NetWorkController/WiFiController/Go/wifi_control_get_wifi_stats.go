package main

/*
#include <stdint.h>

typedef struct
{
	uint64_t received;
	uint64_t sent;
} WiFiStats;
*/
import "C"
import (
	"encoding/json"
	"os/exec"
)

//export GetWiFiStats
func GetWiFiStats(stats *C.WiFiStats) C.int {
	if stats == nil {
		return -1
	}

	output, err := exec.Command(
		"powershell.exe",
		"-NoProfile",
		"-Command",
		"src\\logic\\modules\\WindowsAPIs\\NetWorkController\\WiFiController\\Scripts\\WiFiMonitorGetWiFiStats.ps1",
	).Output()

	if err != nil {
		return -2
	}

	var result struct {
		Received uint64
		Sent     uint64
	}

	if err := json.Unmarshal(output, &result); err != nil {
		return -3
	}

	stats.received = C.uint64_t(result.Received)
	stats.sent = C.uint64_t(result.Sent)

	return 0
}
