CC = clang
DLL = LocalServerConnect.dll
IMPORT_LIB = libLocalServerConnect.dll.a
TARGET = --target=aarch64-w64-windows-gnu

.PHONY: all clean

all: $(DLL)

$(DLL): LocalServerConnect.asm LocalServerConnect.h
	$(CC) $(TARGET) -shared -o $@ LocalServerConnect.asm \
		-Wl,--export-all-symbols -Wl,--out-implib,$(IMPORT_LIB) -lws2_32

clean:
	rm -f $(DLL) $(IMPORT_LIB)
