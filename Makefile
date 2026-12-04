ARCH ?= arm64

ifeq ($(ARCH),arm64)
MSYS2_PREFIX = C:/msys64/clangarm64
CXX = $(MSYS2_PREFIX)/bin/clang++.exe
CC = $(MSYS2_PREFIX)/bin/clang.exe
FC = $(MSYS2_PREFIX)/bin/flang.exe
FORTRAN_MODULE_FLAGS = -module-dir dll
PKG_CONFIG = $(MSYS2_PREFIX)/bin/pkg-config.exe
export PKG_CONFIG_PATH := $(MSYS2_PREFIX)/lib/pkgconfig;$(MSYS2_PREFIX)/share/pkgconfig
ASM_SRCS = src/logic/modules/Mathematics/aarch64.S \
	   src/logic/modules/Assemblys/Print/AsmPrint-aarch64.S
ARM64_SVD_DLL = dll/__arm64_svd.dll
IPV4_IMPORT_LIB = src/logic/modules/WindowsAPIs/NetWorkController/Assembly/core/ipv4.lib
SWIFT_MATH_DLL = dll/swift_math.dll
SWIFT_MATH_IMPORT_LIB = dll/swift_math.lib
SWIFT_MATH_SOURCE = src/logic/modules/Mathematics/Swift/main.swift
SWIFT_MATH_BUILD_SCRIPT = src/logic/modules/Mathematics/Swift/build.ps1
RPC_CFLAGS = -D__RPC_WIN64__
else ifeq ($(ARCH),x86_64)
export PKG_CONFIG_PATH := C:/msys64/mingw64/lib/pkgconfig;C:/msys64/mingw64/share/pkgconfig
CXX = g++
CC = gcc
FC = gfortran
FORTRAN_MODULE_FLAGS = -J dll
PKG_CONFIG = pkg-config
RPC_CFLAGS =
ASM_SRCS = src/logic/modules/Mathematics/x86-64.ASM \
	   src/logic/modules/Assemblys/Print/AsmPrint.asm
else
$(error Unsupported ARCH '$(ARCH)'; use x86_64 or arm64)
endif

CXXFLAGS = -Wall -Wextra -O2 -std=c++17 -Iinclude $(shell $(PKG_CONFIG) --cflags gtkmm-4.0)
LIBS = $(shell $(PKG_CONFIG) --libs gtkmm-4.0) -lole32 -loleaut32 -lpdh -lwlanapi -lbthprops -lws2_32 -lrpcns4 -lrpcrt4 -lwinmm
LIBS += $(IPV4_IMPORT_LIB)
ifeq ($(ARCH),arm64)
LIBS += $(SWIFT_MATH_IMPORT_LIB)
endif
WIDL ?= widl

# 実行ファイル名
TARGET = MyLang.exe

# Goネットワークモジュール
GO_NETWORK_DIR = src/logic/modules/WindowsAPIs/NetWorkController/Go
GO_NETWORK_SOURCES = $(wildcard $(GO_NETWORK_DIR)/network_*.go) \
                     $(GO_NETWORK_DIR)/network.go \
                     $(GO_NETWORK_DIR)/wlan_windows.go
GO_NETWORK_SOURCE_NAMES = $(notdir $(GO_NETWORK_SOURCES))

# RPCインターフェース
RPC_IDL = src/logic/modules/WindowsAPIs/ServiceInterfacesController/MyInterface.idl
RPC_HEADER = src/logic/modules/WindowsAPIs/ServiceInterfacesController/MyInterface.h
RPC_SERVER_STUB = src/logic/modules/WindowsAPIs/ServiceInterfacesController/MyInterface_s.c
RPC_SERVER_STUB_OBJ = src/logic/modules/WindowsAPIs/ServiceInterfacesController/MyInterface_s.$(ARCH).o

# ソースファイルのリスト
SRCS = main.cpp \
	   src/logic/modules/WindowsAPIs/ServiceInterfacesController/RpcServer.cpp \

# オブジェクトファイル名のリバース生成
ASM_OBJS = $(patsubst %.ASM,%.o,$(filter %.ASM,$(ASM_SRCS))) \
	   $(patsubst %.asm,%.o,$(filter %.asm,$(ASM_SRCS))) \
	   $(patsubst %.S,%.o,$(filter %.S,$(ASM_SRCS)))
FORTRAN_DIR = src/logic/modules/Mathematics/Fortran
FORTRAN_OBJS = $(FORTRAN_DIR)/FORTRAN_ADD.$(ARCH).o \
               $(FORTRAN_DIR)/FORTRAN_SUCTRACT.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_MULTIPLY.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_QUOTIENT.$(ARCH).o \
               $(FORTRAN_DIR)/FORTRAN_POWER.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_SIN.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_COS.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_TAN.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_ASIN.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_ACOS.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_ATAN.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_3POWER.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_SQRT.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_EXP.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_LOG.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_LOG10.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_GAMMA.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_AIMAG.$(ARCH).o \
               $(FORTRAN_DIR)/FORTRAN_LINEAR_EQUATION.$(ARCH).o \
               $(FORTRAN_DIR)/FORTRAN_QUADRATIC_EQUATION.$(ARCH).o \
               $(FORTRAN_DIR)/FORTRAN_CUBIC_EQUATION.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_INTEGRAL.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_DOUBLE_INTEGRAL.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_TRIPLE_INTEGRAL.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_SUMMATION.$(ARCH).o \
			   $(FORTRAN_DIR)/FORTRAN_DIFFERENTIATE.$(ARCH).o
OBJS = $(SRCS:.cpp=.$(ARCH).o) $(ASM_OBJS) $(RPC_SERVER_STUB_OBJ) $(FORTRAN_OBJS)

ifeq ($(OS),Windows_NT)
RM = cmd /C del /Q /F
else
RM = rm -f
endif

all: $(TARGET)

$(TARGET): $(OBJS) $(ARM64_SVD_DLL) $(SWIFT_MATH_DLL) $(SWIFT_MATH_IMPORT_LIB) Makefile
	$(CXX) $(OBJS) -o $(TARGET) $(LIBS)
ifeq ($(ARCH),arm64)
	cmd /C copy /Y dll\swift_math.dll swift_math.dll
endif

ifeq ($(ARCH),arm64)
$(SWIFT_MATH_IMPORT_LIB): $(SWIFT_MATH_SOURCE) $(SWIFT_MATH_BUILD_SCRIPT) | dll
	powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$(SWIFT_MATH_BUILD_SCRIPT)"

$(SWIFT_MATH_DLL): $(SWIFT_MATH_IMPORT_LIB)
	cmd /C if not exist dll\swift_math.dll powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$(SWIFT_MATH_BUILD_SCRIPT)"

swift-math: $(SWIFT_MATH_DLL) $(SWIFT_MATH_IMPORT_LIB)
endif

# ARM64 SVD assembly DLL
$(ARM64_SVD_DLL): src/logic/modules/Mathematics/Assembly/__arm64_svd.asm | dll
	$(CXX) -shared -x assembler -Wl,--export-all-symbols -o $@ $<

arm64-svd: $(ARM64_SVD_DLL)

dll:
	mkdir -p $@

# RPCスタブをIDLから生成
$(RPC_HEADER): $(RPC_IDL)
	$(WIDL) --win64 -h -o $@ $<

$(RPC_SERVER_STUB): $(RPC_IDL) $(RPC_HEADER)
	$(WIDL) --win64 -s -o $@ $<

$(SRCS:.cpp=.$(ARCH).o): $(RPC_HEADER)

main.$(ARCH).o: src/ui/ui.hpp src/logic/modules/Mathematics.hpp \
                $(FORTRAN_DIR)/Fortrannsp.h $(FORTRAN_DIR)/Fortran.h

$(RPC_SERVER_STUB_OBJ): $(RPC_SERVER_STUB) $(RPC_HEADER)
	$(CC) $(RPC_CFLAGS) -Isrc/logic/modules/WindowsAPIs/ServiceInterfacesController -c $< -o $@

$(FORTRAN_DIR)/%.$(ARCH).o: $(FORTRAN_DIR)/%.f90 | dll
	$(FC) $(FORTRAN_MODULE_FLAGS) -c $< -o $@

# 個別のコンパイルルール
%.arm64.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.x86_64.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.ASM
	$(CXX) -x assembler -c $< -o $@

%.o: %.asm
	$(CXX) -x assembler -c $< -o $@

%.o: %.S
	$(CXX) -c $< -o $@

clean:
	$(RM) $(OBJS) \
		main.x86_64.o main.arm64.o \
		src/logic/modules/WindowsAPIs/ServiceInterfacesController/RpcServer.x86_64.o \
		src/logic/modules/WindowsAPIs/ServiceInterfacesController/RpcServer.arm64.o \
		src/logic/modules/WindowsAPIs/ServiceInterfacesController/MyInterface_s.x86_64.o \
		src/logic/modules/WindowsAPIs/ServiceInterfacesController/MyInterface_s.arm64.o \
		src/logic/modules/Mathematics/x86-64.o src/logic/modules/Mathematics/aarch64.o \
		dll/__arm64_svd.dll \
		src/logic/modules/Assemblys/Print/AsmPrint.o \
		src/logic/modules/Assemblys/Print/AsmPrint-aarch64.o \
		$(TARGET) $(RPC_HEADER) $(RPC_SERVER_STUB)

# Windowsでの実行用
run: all
	./$(TARGET)

# GoネットワークDLLをビルド
network:
	cd $(GO_NETWORK_DIR) && go build -trimpath -buildmode=c-shared -o gonetwork.dll $(GO_NETWORK_SOURCE_NAMES)

# Go Wi-FiモニターDLLをビルド
wifi:
ifeq ($(ARCH),arm64)
	cmd /C src\logic\modules\WindowsAPIs\NetWorkController\WiFiController\Go\build-arm64.cmd
else
	cd src/logic/modules/WindowsAPIs/NetWorkController && \
		go build -trimpath -mod=vendor -buildmode=c-shared -o WiFiController/Go/WiFiMonitor.dll ./WiFiController/Go
endif

# Fortran DLLをビルド
fortran-add: | dll
	powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$(FORTRAN_DIR)/build_fortran_dll.ps1"

# Fortran DLLテスト
fortran-test: fortran-add
	gcc -I. -o fortran_add_test.exe $(FORTRAN_DIR)/fortran_add_test.c -L./dll -lfortran_add
	.\fortran_add_test.exe

fortran-math-handler-test: $(FORTRAN_OBJS)
	$(CXX) $(CXXFLAGS) -I. -o fortran_math_handler_test.exe $(FORTRAN_DIR)/fortran_math_handler_test.cpp $(FORTRAN_OBJS) $(LIBS)
	.\fortran_math_handler_test.exe

fortran-linear-equation-test: $(FORTRAN_DIR)/FORTRAN_LINEAR_EQUATION.$(ARCH).o
	$(CC) -I$(FORTRAN_DIR) -o fortran_linear_equation_test.exe $(FORTRAN_DIR)/fortran_linear_equation_test.c $<
	.\fortran_linear_equation_test.exe

fortran-aimag-test: $(FORTRAN_DIR)/FORTRAN_AIMAG.$(ARCH).o
	$(CC) -o fortran_aimag_test.exe $(FORTRAN_DIR)/fortran_aimag_test.c $<
	.\fortran_aimag_test.exe

fortran-quadratic-equation-test: $(FORTRAN_DIR)/FORTRAN_QUADRATIC_EQUATION.$(ARCH).o
	$(CC) -I$(FORTRAN_DIR) -o fortran_quadratic_equation_test.exe $(FORTRAN_DIR)/fortran_quadratic_equation_test.c $<
	.\fortran_quadratic_equation_test.exe

fortran-cubic-equation-test: $(FORTRAN_DIR)/FORTRAN_CUBIC_EQUATION.$(ARCH).o
	$(CC) -I$(FORTRAN_DIR) -o fortran_cubic_equation_test.exe $(FORTRAN_DIR)/fortran_cubic_equation_test.c $<
	.\fortran_cubic_equation_test.exe

fortran-integral-test: $(FORTRAN_DIR)/FORTRAN_INTEGRAL.$(ARCH).o
	$(CC) -I$(FORTRAN_DIR) -o fortran_integral_test.exe $(FORTRAN_DIR)/fortran_integral_test.c $<
	.\fortran_integral_test.exe

fortran-triple-integral-test: $(FORTRAN_DIR)/FORTRAN_TRIPLE_INTEGRAL.$(ARCH).o
	$(CC) -I$(FORTRAN_DIR) -o fortran_triple_integral_test.exe $(FORTRAN_DIR)/fortran_triple_integral_test.c $<
	.\fortran_triple_integral_test.exe

# Fortran C言語サンプルをコンパイル
fortran-sample-c: fortran-add
	gcc -o fortran_add_caller.exe $(FORTRAN_DIR)/fortran_add_caller.c -L./dll -lfortran_add
	@echo "Run with: .\fortran_add_caller.exe"

# Fortran C++サンプルをコンパイル
fortran-sample-cpp: fortran-add
	g++ -o fortran_add_caller_cpp.exe $(FORTRAN_DIR)/fortran_add_caller_cpp.cpp -L./dll -lfortran_add
	@echo "Run with: .\fortran_add_caller_cpp.exe"

# Fortranすべてのターゲット
fortran-all: fortran-add fortran-sample-c fortran-sample-cpp fortran-test

.PHONY: all arm64-svd clean run network wifi swift-math fortran-add fortran-test fortran-math-handler-test fortran-linear-equation-test fortran-quadratic-equation-test fortran-cubic-equation-test fortran-integral-test fortran-triple-integral-test fortran-aimag-test fortran-sample-c fortran-sample-cpp fortran-all