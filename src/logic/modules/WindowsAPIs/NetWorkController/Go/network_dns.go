package main

import (
	"context"
	"net"
)

func resolveHost(ctx context.Context, host string) ([]net.IPAddr, error) {
	return net.DefaultResolver.LookupIPAddr(ctx, host)
}
