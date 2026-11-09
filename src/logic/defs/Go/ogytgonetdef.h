#ifndef OGYTGONETDEF_H
#define OGYTGONETDEF_H

#include <string>

#define GONETDLL "src/logic/modules/WindowsAPIs/NetworkController/Go/gonetwork.dll"

typedef int (*GONETWORK)(void);
typedef int (*FETCHHTTPFN)(char *, unsigned char **, size_t *);
typedef int (*GETREQUESTFN)(char *);
typedef void (*FREERESPONSEFN)(unsigned char *);

typedef const std::string GODLL;
typedef const std::string &GOSTRING;
typedef const char GOCHAR;

typedef unsigned char GOUCHAR;
typedef GOUCHAR *PGOUCHAR;

typedef GOCHAR *PGOCHAR;
typedef PGOCHAR GOMODULENAME;

typedef GOSTRING REQUESTURL;

typedef PGOUCHAR GORESPONSE;

#endif // OGYTGONETDEF_H