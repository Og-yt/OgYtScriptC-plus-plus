# Fortran DLL 足し算プログラム - 実装完了

## 🎯 プロジェクト概要

このプロジェクトでは、**Fortranで足し算を行う関数を作成し、Windows DLLとしてコンパイルしてC/C++から呼び出せるようにした**実装を提供しています。

## ✨ 主な機能

- ✅ Fortlan で足し算を実装
- ✅ ISO_C_BINDING を使用したC互換インターフェース
- ✅ DLL化対応（.dll 形式）
- ✅ C言語から直接呼び出し可能
- ✅ C++ラッパークラス提供
- ✅ 包括的なテストスイート
- ✅ ビルドスクリプト自動化

## 📦 提供ファイル一覧

### Fortran ソースコード
| ファイル | 説明 |
|---------|------|
| `src/logic/modules/Mathematics/Fortran/FORTRAN_ADD.f90` | Fortran DLL ソース（ISO_C_BINDING対応） |

### C/C++ インターフェース
| ファイル | 説明 |
|---------|------|
| `fortran_add.h` | C/C++ ヘッダファイル（関数プロトタイプ） |
| `src\logic\modules\Mathematics\Fortran\fortran_add_caller.c` | C言語 サンプルプログラム |
| `src\logic\modules\Mathematics\Fortran\fortran_add_caller_cpp.cpp` | C++ サンプルプログラム（ラッパークラス付き） |

### ビルド・テスト
| ファイル | 説明 |
|---------|------|
| `src\logic\modules\Mathematics\Fortran\build_fortran_dll.bat` | Windows バッチスクリプト |
| `src\logic\modules\Mathematics\Fortran\build_fortran_dll.ps1` | PowerShell 自動ビルドスクリプト |
| `src\logic\modules\Mathematics\Fortran\fortran_add_test.c` | 自動テストスイート |
| `Makefile` | Fortran DLLターゲット追加済み |

### ドキュメント
| ファイル | 説明 |
|---------|------|
| `FORTRAN_DLL_BUILD_GUIDE.md` | 詳細ビルドガイド |
| `FORTRAN_DLL_IMPLEMENTATION.md` | 実装概要と使用方法 |
| `README_FORTRAN.md` | このファイル |

## 🚀 クイックスタート

### ステップ1: 前提条件のインストール

Fortran コンパイラをインストールしてください（以下のいずれか）:

**MinGW-w64（無料・推奨）**
```powershell
# 以下のURLからダウンロード
# https://www.mingw-w64.org/

# インストール後、PowerShell で確認
gfortran --version
```

**Intel OneAPI（有料・高性能）**
```powershell
# 以下のURLからダウンロード
# https://www.intel.com/developer/tools/oneapi

# インストール後、PowerShell で確認
ifort --version
```

### ステップ2: Fortran DLL をビルド

**方法A: Makefile を使用（推奨）**
```bash
# 自動ビルド
make fortran-add

# テスト実行
make fortran-test

# サンプルプログラムのコンパイル
make fortran-sample-c    # C言語版
make fortran-sample-cpp  # C++版

# すべてビルド
make fortran-all
```

**方法B: PowerShell スクリプト**
```powershell
.\src\logic\modules\Mathematics\Fortran\build_fortran_dll.ps1
```

**方法C: バッチスクリプト**
```cmd
.\src\logic\modules\Mathematics\Fortran\build_fortran_dll.bat
```

### ステップ3: サンプルプログラムを実行

```bash
# C言語版
make fortran-sample-c
.\fortran_add_caller.exe

# C++版
make fortran-sample-cpp
.\fortran_add_caller_cpp.exe
```

## 📚 使用方法

### C言語での使用

```c
#include <stdio.h>
#include "fortran_add.h"

int main() {
    float a = 10.5f;
    float b = 20.3f;
    float result = 0.0f;
    
    // Subroutine版
    fortran_add(&a, &b, &result);
    printf("結果: %.1f\n", result);  // 30.8
    
    // Function版
    float result2 = fortran_add_func(&a, &b);
    printf("結果: %.1f\n", result2); // 30.8
    
    return 0;
}
```

**コンパイル:**
```bash
gcc -o my_program.exe my_program.c -L./dll -lfortran_add
```

### C++ での使用

```cpp
#include <iostream>
#include "fortran_add.h"

class MathUtils {
public:
    static float add(float a, float b) {
        float result = 0.0f;
        fortran_add(&a, &b, &result);
        return result;
    }
};

int main() {
    float result = MathUtils::add(10.5f, 20.3f);
    std::cout << "結果: " << result << std::endl;  // 30.8
    return 0;
}
```

**コンパイル:**
```bash
g++ -o my_program.exe my_program.cpp -L./dll -lfortran_add
```

## 🔧 Fortran ソースコードの詳細

```fortran
! Module: fortran_add_module
! 説明: C言語から呼び出し可能な足し算関数

MODULE fortran_add_module
    USE, INTRINSIC :: ISO_C_BINDING
    IMPLICIT NONE

CONTAINS
    ! Subroutine版: 結果をポインタで返す
    SUBROUTINE fortran_add(a, b, result) BIND(C, NAME="fortran_add")
        REAL(C_FLOAT), INTENT(IN) :: a, b
        REAL(C_FLOAT) :: result
        result = a + b
    END SUBROUTINE fortran_add

    ! Function版: 結果を戻り値で返す
    FUNCTION fortran_add_func(a, b) BIND(C, NAME="fortran_add_func")
        REAL(C_FLOAT), INTENT(IN) :: a, b
        REAL(C_FLOAT) :: fortran_add_func
        fortran_add_func = a + b
    END FUNCTION fortran_add_func

END MODULE fortran_add_module
```

**重要な特徴:**
- `ISO_C_BINDING`: C言語との相互運用性を実現
- `BIND(C, NAME="...")`: C互換の名前を指定（ネーム・マングリングなし）
- `REAL(C_FLOAT)`: C言語の float（32-bit）に対応
- `INTENT(IN)`: 入力引数を参照渡し

## 🧪 テスト

### 自動テストの実行

```bash
make fortran-test
```

テストケース:
- ✅ ゼロ + ゼロ = 0
- ✅ 1 + 2 = 3（正の整数）
- ✅ -1 + -2 = -3（負の整数）
- ✅ -1 + 2 = 1（混合符号）
- ✅ 3.5 + 2.5 = 6.0（小数）
- ✅ 1.5 + (-1.5) = 0（対称な負の数）
- ✅ 100.5 + 50.25 = 150.75（大きな数）

## 📊 生成されるファイル

ビルド後、以下のファイルが生成されます:

```
dll/
├── fortran_add.dll      # メインのDLLファイル
└── (libfortran_add.a)   # MinGWの場合のスタティックライブラリ
```

## ⚠️ トラブルシューティング

### エラー: "gfortran/ifort not found"
```powershell
# PowerShell を再起動してから実行してください
# またはコンパイラのインストールを確認してください
gfortran --version
ifort --version
```

### エラー: "DLL not found"
```powershell
# PATHに dll ディレクトリを追加
$env:PATH += ";$(pwd)\dll"

# または同じディレクトリにコピー
Copy-Item dll\fortran_add.dll .
```

### エラー: "undefined reference to `fortran_add'"
```bash
# リンクオプションを確認
# -L./dll -lfortran_add が指定されているか確認

# DLLが正しくビルドされたか確認
dir dll\fortran_add.dll
```

## 🔗 ファイル関連図

```
┌─────────────────────────────────────────────┐
│   FORTRAN_ADD.f90                           │
│   (Fortran ソースコード)                    │
└────────────────┬────────────────────────────┘
                 │ gfortran/ifort でコンパイル
                 ↓
┌─────────────────────────────────────────────┐
│   dll/fortran_add.dll                       │
│   (Windows DLL)                             │
└────────────────┬────────────────────────────┘
                 │
        ┌────────┴─────────────┬──────────────┐
        ↓                      ↓              ↓
   ┌────────────┐      ┌──────────────┐   ┌──────────────┐
   │ C Program  │      │ C++ Program  │   │ Test Program │
   │ (gcc)      │      │ (g++)        │   │ (gcc)        │
   └────────────┘      └──────────────┘   └──────────────┘
```

## 📖 関連ドキュメント

詳細な情報は以下のドキュメントを参照してください:

1. **FORTRAN_DLL_BUILD_GUIDE.md** - 詳細なビルド方法
2. **FORTRAN_DLL_IMPLEMENTATION.md** - 実装詳細と使用方法

## 🎓 学習リソース

### Fortran ISO_C_BINDING
- [GNU Fortran - ISO_C_BINDING](https://gcc.gnu.org/onlinedocs/gfortran/ISO_Binding.html)
- [Intel Fortran Documentation](https://www.intel.com/content/www/en/us/docs/fortran-compiler/)

### MinGW-w64
- [MinGW-w64 Official Site](https://www.mingw-w64.org/)
- [Installation Guide](https://www.mingw-w64.org/online-installer/)

### Windows DLL プログラミング
- [Microsoft - Create DLLs](https://learn.microsoft.com/en-us/cpp/build/dlls-cpp)
- [Windows DLL Export/Import](https://learn.microsoft.com/en-us/cpp/build/exporting-from-a-dll)

## 💡 次のステップ

このプロジェクトを拡張するアイデア:

1. **数学関数の追加**
   - 引き算、掛け算、割り算
   - 三角関数（sin, cos, tan）
   - 統計関数（平均、標準偏差など）

2. **配列操作**
   - 配列の要素ごとの演算
   - 行列演算

3. **パフォーマンス最適化**
   - SIMD最適化
   - 並列化（OpenMP）

4. **型のサポート拡張**
   - 倍精度（REAL(C_DOUBLE)）
   - 複素数（COMPLEX）

## ✅ チェックリスト

実装完了した項目:

- ✅ Fortran ソースコード（ISO_C_BINDING対応）
- ✅ DLL ビルドスクリプト（PowerShell / Batch）
- ✅ C言語 サンプルプログラム
- ✅ C++ サンプルプログラム（ラッパークラス）
- ✅ ヘッダファイル
- ✅ 自動テストスイート
- ✅ Makefile統合
- ✅ 詳細ドキュメント

## 📝 ライセンス

このプロジェクトは MIT ライセンス下で提供されています。

## 🤝 貢献

改善提案やバグ報告は、プロジェクトのIssueページにお願いします。

---

**最終更新**: 2026-11-29
**作成者**: Copilot SDK in VS Code
**プロジェクト**: OgYtScriptC++ / Og-yt
