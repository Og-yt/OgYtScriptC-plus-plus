#ifndef OGYTGONETDEF_H
#define OGYTGONETDEF_H

#include <windows.h>
#include <string>

#include <cstdint>
#include <algorithm>
#include <memory>
#include <mutex>
#include <vector>

#define GONETDLL "src/logic/modules/WindowsAPIs/NetworkController/Go/gonetwork.dll"
#define GOTESTDLL "src/logic/modules/WindowsAPIs/NetworkController/Test/Go/gonetwork.dll"
#define GOCOOKIEDLL "src/logic/modules/WindowsAPIs/NetworkController/Cookie/Go/gonetwork.dll"
#define GOHTTPTRACEDLL "src/logic/modules/WindowsAPIs/NetworkController/httptrace/Go/gonetwork.dll"
#define GOHTTPUTILITYDLL "src/logic/modules/WindowsAPIs/NetworkController/HTTPUtility/Go/gonetwork.dll"
#define GOFCGIDLL "src/logic/modules/WindowsAPIs/NetworkController/fCGI/Go/gonetwork.dll"

#define GOWIFIDLL "src/logic/modules/WindowsAPIs/NetWorkController/WiFiController/Go/WiFiMonitor.dll"

#define NIL NULL
#define nil NULL

using REMOVEPTR_PTR = std::unique_ptr<std::remove_pointer<HMODULE>::type, decltype(&FreeLibrary)>;
using GOWIFIREMOVEPOINTER = std::unique_ptr<std::remove_pointer<HMODULE>::type, decltype(&FreeLibrary)>;

typedef struct _WIFISTATS
{
	uint64_t received;
	uint64_t sent;
} WIFISTATS, *PWIFISTATS;

typedef struct _WIFIPACKET
{
	char sourceIP[46];
	char destinationIP[46];
	uint16_t sourcePort;
	uint16_t destinationPort;
	uint8_t protocol;
	uint32_t packetSize;
} WIFIPACKET, *PWIFIPACKET;

typedef int (*GONETWORK)(void);
typedef int (*FETCHHTTPFN)(char *, unsigned char **, size_t *);
typedef int (*GETREQUESTFN)(char *);
typedef void (*FREERESPONSEFN)(unsigned char *);

typedef std::remove_pointer<HMODULE>::type REMOVEPOINTER;
typedef std::vector<char> WRITABLE;
typedef std::mutex MUTEX;
typedef std::lock_guard<std::mutex> LOCK;
typedef const std::string GODLL;
typedef const std::string &GOSTRING;
typedef const char GOCCHAR;
typedef int GONETAPIRESULT, GOWIFICTRLAPIRESULT, GOINT;
typedef char GOCHAR;
typedef unsigned char GOUCHAR;
typedef bool GOBOOL;
typedef int32_t GOINT32;
typedef uint8_t GOUINT8;
typedef uint16_t GOUINT16;

typedef GOUINT8 *PGOUINT8;
typedef GOUINT16 *PGOUINT16;

typedef GOINT *PGOINT;

/* unsigned char* */
typedef GOUCHAR *PGOUCHAR;

/* char* */
typedef GOCHAR *PGOCHAR;

/* const char* */
typedef GOCCHAR *PGOCCHAR;

/* int */
typedef GOINT GOPORT;
typedef GOINT GOSTATUS;
typedef GOINT GOTIMEOUTMS;
typedef GOINT GOLENGTH;

typedef GOINT GODEVICECODE;
typedef GOINT GOBYTECOUNT;
typedef GOINT GOBUFFERSIZE;
typedef GOINT GOTIMEOUT;
typedef GOINT GOCOUNT;
typedef GOINT GOMAXLENGTH;
typedef GOINT GOLINKTYPE;
typedef GOINT GOPAYLOADLENGTH;

/* *int */
typedef PGOINT GOOUTLEN;
typedef GOINT32 GOSNAPLEN;

typedef PGOCCHAR GOMODULENAME;

typedef GOSTRING REQUESTURL;
typedef GOSTRING GOFUNCNAME;

typedef PGOUCHAR GORESPONSE;

typedef PGOCHAR GOIPADDR;
typedef PGOCHAR GOHOSTNAME;
typedef PGOCHAR GOPORTNUM;
typedef PGOCHAR GOSVCPATH;
typedef PGOCHAR GOSVCMSG;
typedef PGOCHAR GOROUTE;
typedef PGOCHAR GOROOT;
typedef PGOCHAR GOFILENAME;
typedef PGOCHAR GOCERTFILE;
typedef PGOCHAR GOKEYFILE;
typedef PGOCHAR GORAWKEY;
typedef PGOCHAR GODATA;
typedef PGOCHAR GOMESSAGE;
typedef PGOCHAR GOMETHOD;
typedef PGOCHAR GOURL;
typedef PGOCHAR GOCONTENTTYPE;
typedef PGOCHAR GOCOOKIENAME;
typedef PGOCHAR GOCOOKIEVALUE;
typedef PGOCHAR GOKEY;
typedef PGOCHAR GOVALUE;
typedef PGOCHAR GOWIFICAPTURE;
typedef PGOCHAR GODEVICE;
typedef PGOCHAR GOPAYLOAD;
typedef PGOCHAR GOIFACE;

/* bool */
typedef GOBOOL GOPROMISCUOUS;

/* int32_t */
typedef PGOCHAR GOFILE;
typedef PGOCHAR GOEXPR;
typedef PGOCHAR GOETHERNET;
typedef PGOCHAR GOIPV4;
typedef PGOCHAR GOUDP;
typedef PGOCHAR GONAME;

/* uint8_t */
typedef PGOUINT8 GOTRASDATA;

/* uint16_t */
typedef PGOUINT16 GOSRCPORT16;
typedef PGOUINT16 GODSTPORT16;

#endif // OGYTGONETDEF_H