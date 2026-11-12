#ifndef IPV4_H
#define IPV4_H

#include "../../../../defs/API/assemblydef.h"

#ifdef __cplusplus
extern "C" {
#endif

__declspec(dllimport)
void BuildIPv4Header(ASMBUFFER buffer);

#ifndef __cplusplus
}
#endif

#endif // IPV4_H