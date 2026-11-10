#ifndef OGYTRUSTSECUREDEF_H
#define OGYTRUSTSECUREDEF_H

#include <cstdint>

struct AclInfo
{
    int32_t has_owner;
    int32_t has_dacl;
};

using GetFileAclFn = uint32_t (*)(const uint16_t *, size_t, AclInfo *);
using SecureCompareFn = bool (*)(const uint8_t *, const uint8_t *, size_t);

#endif // OGYTRUSTSECUREDEF_H