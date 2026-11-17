#ifndef OGYTFILEDEF_H
#define OGYTFILEDEF_H

#include <string>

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