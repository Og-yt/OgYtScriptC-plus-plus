# Fortran DLL 実装ガイド

## 📋 プロジェクト概要

このプロジェクトは、Fortranで実装した足し算関数をWindows DLLとしてコンパイルし、C/C++から呼び出すための実装です。

## 📁 ファイル構成

```
OgYtScriptC++/
├── src/logic/modules/Mathematics/Fortran/
│   └── FORTRAN_ADD.f90           # Fortranソースコード（DLL用）
├── fortran_add.h                  # C/C++ ヘッダファイル
├── src\logic\modules\Mathematics\Fortran\fortran_add_caller.c           # C言語 サンプルプログラム
├── src\logic\modules\Mathematics\Fortran\fortran_add_caller_cpp.cpp     # C++ サンプルプログラム
├── src\logic\modules\Mathematics\Fortran\fortran_add_test.c             # テストコード
├── src\logic\modules\Mathematics\Fortran\build_fortran_dll.bat          # Windows バッチビルドスクリプト
├── src\logic\modules\Mathematics\Fortran\build_fortran_dll.ps1          # PowerShell ビルドスクリプト
├── FORTRAN_DLL_BUILD_GUIDE.md     # 詳細ビルドガイド
└── dll/
    └── fortran_add.dll            # 生成されるDLL（ビルド後）
```

## 🔧 Fortran ソースコード

### FORTRAN_ADD.f90
- ISO_C_BINDING を使用してC言語との相互運用性を確保
- 2つのインターフェース提供:
  1. **fortran_add** (Subroutine版): 結果をポインタで返す
  2. **fortran_add_func** (Function版): 結果を戻り値で返す

**主な特徴:**
- C互換の FLOAT (32-bit 浮動小数点数) を使用
- BIND(C) を指定して自動的にネーム・マングリングなし
- 参照渡し（Cからはポインタを渡す）

## 🚀 ビルド方法

### 前提条件
Fortranコンパイラがインストールされていることが必須です:
- **MinGW-w64** (無料推奨): https://www.mingw-w64.org/
- **Intel OneAPI** (有料高性能): https://www.intel.com/developer/tools/oneapi

### 方法1: PowerShellスクリプト（推奨）
```powershell
# 管理者権限で実行ポリシーを変更
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser

# ビルド実行
.\src\logic\modules\Mathematics\Fortran\build_fortran_dll.ps1

# テスト実行も含める
.\src\logic\modules\Mathematics\Fortran\build_fortran_dll.ps1 -RunTests
```

### 方法2: バッチスクリプト
```cmd
.\src\logic\modules\Mathematics\Fortran\build_fortran_dll.bat
```

### 方法3: 手動コマンドライン
**gfortran使用:**
```bash
gfortran -shared -fPIC -o dll\fortran_add.dll src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90
```

**ifort使用:**
```bash
ifort /dll /o "dll\fortran_add.dll" src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90
```

## 💻 C/C++ からの呼び出し

### 1. ヘッダファイルをインクルード
```c
#include "fortran_add.h"
```

### 2. Subroutine版の使用例
```c
#include <stdio.h>
#include "fortran_add.h"

int main() {
    float a = 10.5f;
    float b = 20.3f;
    float result = 0.0f;
    
    // Fortran関数を呼び出し
    fortran_add(&a, &b, &result);
    
    printf("Result: %.1f + %.1f = %.1f\n", a, b, result);
    return 0;
}
```

### 3. Function版の使用例
```c
#include <stdio.h>
#include "fortran_add.h"

int main() {
    float a = 10.5f;
    float b = 20.3f;
    
    // Fortran関数を呼び出し
    float result = fortran_add_func(&a, &b);
    
    printf("Result: %.1f + %.1f = %.1f\n", a, b, result);
    return 0;
}
```

### 4. C++ ラッパークラスの使用例
```cpp
#include <iostream>
#include "fortran_add.h"

class FortranAddWrapper {
public:
    static float add(float a, float b) {
        float result = 0.0f;
        fortran_add(&a, &b, &result);
        return result;
    }
};

int main() {
    float result = FortranAddWrapper::add(10.5f, 20.3f);
    std::cout << "Result: " << result << std::endl;
    return 0;
}
```

## 🔗 コンパイルと実行

### C プログラムのコンパイル
```bash
gcc -o fortran_add_caller.exe src\logic\modules\Mathematics\Fortran\fortran_add_caller.c -L./dll -lfortran_add
```

### C++ プログラムのコンパイル
```bash
g++ -o fortran_add_caller_cpp.exe src\logic\modules\Mathematics\Fortran\fortran_add_caller_cpp.cpp -L./dll -lfortran_add
```

### テストプログラムのコンパイル
```bash
gcc -I. -o fortran_add_test.exe src\logic\modules\Mathematics\Fortran\fortran_add_test.c -L./dll -lfortran_add
```

### 実行
```bash
# C プログラム
.\fortran_add_caller.exe

# C++ プログラム
.\fortran_add_caller_cpp.exe

# テスト
.\fortran_add_test.exe
```

## 📊 サポートされる機能

| 機能 | Subroutine | Function |
|-----|----------|---------|
| 基本演算（足し算） | ✓ | ✓ |
| ポインタ操作 | ✓ | ✓ |
| 戻り値処理 | ポインタ参照 | 戻り値 |
| C互換性 | ✓ | ✓ |
| パフォーマンス | 高 | 高 |

## ⚠️ トラブルシューティング

### 1. コンパイラが見つからない
```powershell
# インストール確認
gfortran --version
ifort --version

# 見つからない場合はインストール
# MinGW-w64: https://www.mingw-w64.org/
# Intel OneAPI: https://software.intel.com/content/www/en/us/develop/articles/using-the-intel-fortran-compiler-on-windows.html
```

### 2. DLLが見つからない（実行時エラー）
```powershell
# PATHに dll ディレクトリを追加
$env:PATH += ";$(pwd)\dll"

# または、同じディレクトリに配置
Copy-Item dll\fortran_add.dll .
```

### 3. シンボル解決エラー
- DLLが正しくコンパイルされたか確認
- C/Fortran インターフェースが一致しているか確認
- 型のサイズとバイト順序が一致しているか確認

### 4. パフォーマンスの問題
最適化フラグを追加:
```bash
# gfortran
gfortran -shared -fPIC -O3 -march=native -o dll\fortran_add.dll src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90

# ifort
ifort /dll /O3 /arch:AVX2 /o "dll\fortran_add.dll" src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90
```

## 🧪 テスト実行

### 自動テスト
```powershell
# PowerScriptでテスト実行
.\src\logic\modules\Mathematics\Fortran\build_fortran_dll.ps1 -RunTests
```

### 手動テスト
```bash
gcc -I. -o fortran_add_test.exe src\logic\modules\Mathematics\Fortran\fortran_add_test.c -L./dll -lfortran_add
.\fortran_add_test.exe
```

テストケース:
- ✓ ゼロ + ゼロ
- ✓ 正の整数
- ✓ 負の整数
- ✓ 混合符号
- ✓ 小数
- ✓ 大きな数値
- ✓ 対称な負の数

## 📚 参考資料

### Fortran ISO_C_BINDING
- GNU Fortran: https://gcc.gnu.org/onlinedocs/gfortran/ISO_Binding.html
- Intel Fortran: https://www.intel.com/content/www/en/us/docs/fortran-compiler/developer-guide-reference/

### MinGW-w64
- 公式サイト: https://www.mingw-w64.org/
- インストールガイド: https://www.mingw-w64.org/online-installer/

### Intel OneAPI
- 公式サイト: https://www.intel.com/developer/tools/oneapi/
- Fortran Compiler: https://www.intel.com/content/www/en/us/developer/tools/oneapi/fortran-compiler.html

## 📝 ライセンスと著作権

このプロジェクトの実装は MIT ライセンス下で提供されています。

---

**最終更新**: 2026-11-29
**作成者**: Copilot
**プロジェクト**: OgYtScriptC++
