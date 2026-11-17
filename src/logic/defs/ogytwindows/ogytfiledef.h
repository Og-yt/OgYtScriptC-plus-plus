#ifndef OGYTFILEDEF_H
#define OGYTFILEDEF_H

#include <string>
typedef ULFILE FILECTRL4;
typedef int FILECTRLI;
typedef PFVOID FILECTRL8;
typedef const wchar_t CWFILE;

typedef CWFILE *PCWFILE;

typedef const std::string &FILECSTR;
typedef FILECSTR FILEFUNCNAME;

typedef void FVOID;
typedef FVOID *PFVOID;

typedef unsigned long ULFILE;

typedef FILECTRL4 FILEERROR;

typedef PCWFILE FILEPATH;

#endif // OGYTFILEDEF_H