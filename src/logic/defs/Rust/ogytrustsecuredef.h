#ifndef OGYTRUSTSECUREDEF_H
#define OGYTRUSTSECUREDEF_H

#include <cstdint>

/* int */
typedef const int8_t CINT8;
typedef const int16_t CINT16;
typedef const int32_t CINT32;
typedef const int64_t CINT64;

typedef CINT8 *PCINT8;
typedef CINT16 *PCINT16;
typedef CINT32 *PCINT32;
typedef CINT64 *PCINT64;

/* unsigned int */
typedef const uint8_t CUINT8;
typedef const uint16_t CUINT16;
typedef const uint32_t CUINT32;
typedef const uint64_t CUINT64;

typedef CUINT8 *PCUINT8;
typedef CUINT16 *PCUINT16;
typedef CUINT32 *PCUINT32;
typedef CUINT64 *PCUINT64;

typedef const std::string &RUSTFUNCNAME, &RUSTDLLNAME;

typedef CUINT32 RUSTRESULT;

struct AclInfo
{
    int32_t has_owner;
    int32_t has_dacl;
};

using GetFileAclFn = uint32_t (*)(const uint16_t *, size_t, AclInfo *);
using SecureCompareFn = bool (*)(const uint8_t *, const uint8_t *, size_t);

#endif // OGYTRUSTSECUREDEF_H