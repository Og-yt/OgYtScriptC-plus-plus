#ifndef IPV4_H
#define IPV4_H

#include "../../../../../defs/API/assemblydef.h"

#ifdef __cplusplus
extern "C" {
#endif

__declspec(dllimport)
bool BuildIPv4Header(ASMBUFFER buffer);

#ifdef __cplusplus
}
#endif

#endif // IPV4_H