#ifndef OGYTGONETDEF_H
#define OGYTGONETDEF_H

#include <windows.h>
#include <string>

#include <algorithm>
#include <memory>

#define GONETDLL "src/logic/modules/WindowsAPIs/NetworkController/Go/gonetwork.dll"

using LOOKUPHOST = GONETAPIRESULT(*)(GOHOSTNAME);
using LOOKUPCNAME = GONETAPIRESULT(*)(GOHOSTNAME);

typedef int (*GONETWORK)(void);
typedef int (*FETCHHTTPFN)(char *, unsigned char **, size_t *);
typedef int (*GETREQUESTFN)(char *);
typedef void (*FREERESPONSEFN)(unsigned char *);

typedef std::remove_pointer<HMODULE>::type REMOVEPOINTER;
typedef const std::string GODLL;
typedef const std::string &GOSTRING;
typedef const char GOCCHAR;

typedef int GONETAPIRESULT;

typedef char GOCHAR;

typedef unsigned char GOUCHAR;

/* unsigned char* */
typedef GOUCHAR *PGOUCHAR;

/* char* */
typedef GOCHAR *PGOCHAR;

/* const char* */
typedef GOCCHAR *PGOCCHAR;

typedef PGOCCHAR GOMODULENAME;

typedef GOSTRING REQUESTURL;
typedef GOSTRING GOFUNCNAME;

typedef PGOUCHAR GORESPONSE;

typedef PGOCHAR GOIPADDR;
typedef PGOCHAR GOHOSTNAME;

#endif // OGYTGONETDEF_H