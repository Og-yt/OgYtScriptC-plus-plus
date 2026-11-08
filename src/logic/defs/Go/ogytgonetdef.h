#ifndef OGYTGONETDEF_H
#define OGYTGONETDEF_H

#define GONETDLL "src/logic/modules/WindowsAPIs/NetworkController/Go/gonetwork.dll"

typedef int (*GONETWORK)(void);
typedef int (*FETCHHTTPSFN)(char *, unsigned char **, size_t *);
typedef void (*FREERESPONSEFN)(unsigned char *);

typedef const std::string GODLL;
typedef const char GOCHAR;

typedef GOCHAR *PGOCHAR;
typedef PGOCHAR GOMODULENAME;

#endif // OGYTGONETDEF_H