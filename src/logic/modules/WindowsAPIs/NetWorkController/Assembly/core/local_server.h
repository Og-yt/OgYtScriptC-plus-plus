#ifndef LOCAL_SERVER_H
#define LOCAL_SERVER_H

#ifdef __cplusplus
extern "C" {
#endif

// Blocks while serving localhost. Returns a negative Linux errno on failure.
int RunLocalHttpServer(int port);

#ifdef __cplusplus
}
#endif

#endif // LOCAL_SERVER_H
