#ifndef OGYTFILEDEF_H
#define OGYTFILEDEF_H

#include <fileapi.h>
#include <string>

#define GOFILEDLL "src/logic/modules/WindowsAPIs/FileController/API/Go/gofile.dll"

#define CREATEFILEW(filePath) CreateFileW(filePath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
#define DEFAULTFILEFLAGS FILE_NAME_NORMALIZED | VOLUME_NAME_DOS

typedef unsigned long long ULONG64FILE;
typedef unsigned long ULLONGFILE;
typedef ULLONGFILE FILECTRL4;
typedef int FILECTRLI;
typedef const wchar_t CWFILE;

typedef CWFILE *PCWFILE;

typedef const std::string &FILECSTR;
typedef FILECSTR FILEFUNCNAME;

typedef void FILEVOID;
typedef FILEVOID *PFVOID;
typedef PFVOID FILECTRL8;

typedef FILECTRL4 FILEERROR;

typedef PCWFILE FILEPATH;
typedef PCWFILE DIRNAME;

#endif // OGYTFILEDEF_H