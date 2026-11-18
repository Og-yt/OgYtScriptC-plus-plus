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
	"os"
	"os/exec"
)

//export GetWiFiStats
func GetWiFiStats(stats *C.WiFiStats) C.int {
	if stats == nil {
		return -1
	}

	script, err := os.ReadFile("src\\logic\\modules\\WindowsAPIs\\NetWorkController\\WiFiController\\Scripts\\WiFiMonitorGetWiFiStats.ps1")
	if err != nil {
		return -2
	}

	output, err := exec.Command(
		"powershell.exe",
		"-NoProfile",
		"-NonInteractive",
		"-Command",
		string(script),
	).Output()

	if err != nil {
		return -3
	}

	var result struct {
		Received uint64 `json:"Received"`
		Sent     uint64 `json:"Sent"`
	}

	if err := json.Unmarshal(output, &result); err != nil {
		return -4
	}

	stats.received = C.uint64_t(result.Received)
	stats.sent = C.uint64_t(result.Sent)

	return 0
}
