#ifndef OGYTFILEDEF_H
#define OGYTFILEDEF_H

#include <string>

typedef void FVOID;
typedef FVOID *PFVOID;

typedef unsigned long ULFILE;

typedef ULFILE FILECTRL4;
typedef int FILECTRLI;
typedef PFVOID FILECTRL8;

typedef const std::string &FILECSTR;
typedef FILECSTR FILEFUNCNAME;

typedef FILECTRL4 FILEERROR;

#endif // OGYTFILEDEF_H