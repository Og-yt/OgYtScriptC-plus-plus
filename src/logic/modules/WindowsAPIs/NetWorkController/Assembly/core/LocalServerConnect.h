#ifndef LOCAL_SERVER_CONNECT_H
#define LOCAL_SERVER_CONNECT_H

#include <winsock2.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef LOCAL_SERVER_CONNECT_BUILD
#define LOCAL_SERVER_CONNECT_API __declspec(dllexport)
#else
#define LOCAL_SERVER_CONNECT_API __declspec(dllimport)
#endif

// Connects to 127.0.0.1:8080. On failure, returns INVALID_SOCKET and sets
// the Winsock last-error value.
LOCAL_SERVER_CONNECT_API SOCKET LocalServerConnect(void);

// Closes the socket and balances the WSAStartup performed by LocalServerConnect.
// Returns 0 on success or SOCKET_ERROR on failure.
LOCAL_SERVER_CONNECT_API int LocalServerDisconnect(SOCKET connection);

#ifdef __cplusplus
}
#endif

#endif // LOCAL_SERVER_CONNECT_H
