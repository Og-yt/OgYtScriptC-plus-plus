#ifndef OGYTDEF_H
#define OGYTDEF_H

#include <gtkmm.h>

#include <windows.h>

#include <string>
#include <sstream>

#include "defs/ogytwindows.h"
#include "defs/ogytbit.h"
#include "defs/ogytexcept.h"

#include "defs/ogytmathdef.h"

#include "defs/Go/ogytgonetdef.h"
#include "defs/Go/ogytgofiledef.h"
#include "defs/Rust/ogytrustsecuredef.h"

typedef int LINE;
typedef std::string &MESSAGE;
typedef Glib::RefPtr<Gtk::TextBuffer> BUFFER;

/* テキストバッファ */
typedef BUFFER TXBUF;

/* 文字列ストリーム */
typedef std::ostringstream OSTREAM;
typedef OSTREAM OSTERR;

typedef const std::string &FUNCNAME;
typedef bool IMPORT;

/* Array */
typedef const std::string &FARRAY;
typedef const std::string &TYPENAME;
typedef const std::string &ARRVAR;

/* Algorithm */
typedef const std::string &FALG, &FALGORITHM;

/* アーキテクチャ */
typedef const std::string &ARCHTECTURE;

typedef ARCHTECTURE MHARCHTECTURE;

#define POWER1024_3 1024.0 * 1024.0 * 1024.0

#endif // OGYTDEF_H