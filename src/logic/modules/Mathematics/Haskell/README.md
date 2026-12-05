# Haskell Arithmetic FFI - C/C++ 連動実装ガイド

## 📋 プロジェクト概要

このプロジェクトは、Haskellで実装した四則演算（足し算、引き算、掛け算、割り算）をWindows DLLとしてコンパイルし、C/C++から呼び出すための実装です。

Haskellの**Foreign Function Interface (FFI)** を使用して、メモリ安全で高速な計算をC言語との完全な相互運用性で提供します。

## 📁 ファイル構成

```
OgYtScriptC++/
├── src/logic/modules/Mathematics/Haskell/
│   ├── ArithmeticFFI.hs                    # Haskellソースコード（DLL用）
│   ├── haskell_arithmetic.h                # C/C++ ヘッダファイル
│   ├── haskell_arithmetic.cabal            # Cabal プロジェクト設定
│   ├── haskell_arithmetic_test.c           # C言語 テストプログラム
│   ├── haskell_arithmetic_test.cpp         # C++ テストプログラム
│   ├── build_haskell_dll.ps1               # PowerShell ビルドスクリプト
│   ├── build_haskell_dll.bat               # Batch ビルドスクリプト
│   └── README.md                           # このファイル
└── dll/
    └── haskell_arithmetic.dll              # 生成されるDLL（ビルド後）
```

## 🔧 Haskell ソースコード

### ArithmeticFFI.hs
Haskellの FFI（外部関数インターフェース）を使用して、以下の機能を提供します：

**提供される関数:**
1. **haskell_add** - 加算（IO版）
2. **haskell_subtract** - 減算（IO版）
3. **haskell_multiply** - 乗算（IO版）
4. **haskell_divide** - 除算（IO版）
5. **haskell_add_pure** - 加算（Pure版、推奨）
6. **haskell_subtract_pure** - 減算（Pure版）
7. **haskell_multiply_pure** - 乗算（Pure版）
8. **haskell_divide_pure** - 除算（Pure版）

**主な特徴:**
- C言語の `float` 型との完全な互換性
- FFIの `CCALL` 規約により自動的にネーム・マングリングなし
- Pure版とIO版の両方を提供
  - Pure版：高速でシンプル（推奨）
  - IO版：Haskellの抽象化レベルを維持

### haskell_arithmetic.cabal
Haskellプロジェクトの設定ファイル：
- 共有ライブラリ（DLL）としてビルド
- 最適化レベル O2 を使用
- 位置独立コード（fPIC）をサポート

## 🚀 ビルド方法

### 前提条件

以下がインストールされている必要があります：

1. **GHC (Glasgow Haskell Compiler)**
   - インストール: https://www.haskell.org/ghcup/
   - バージョン: 8.10 以上推奨

2. **Cabal** （通常GHCと一緒にインストール）
   - パッケージマネージャー兼ビルドツール

3. **MinGW-w64** （C/C++ コンパイラ）
   - ダウンロード: https://www.mingw-w64.org/
   - 含まれるもの: GCC, G++, Make など

### 方法1: PowerShellスクリプト（推奨、Windows）

```powershell
# 管理者権限で実行ポリシーを変更（初回のみ）
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser

# ビルド実行
.\src\logic\modules\Mathematics\Haskell\build_haskell_dll.ps1

# テスト実行も含める
.\src\logic\modules\Mathematics\Haskell\build_haskell_dll.ps1 -RunTests

# クリーンアップ
.\src\logic\modules\Mathematics\Haskell\build_haskell_dll.ps1 -Clean
```

### 方法2: バッチスクリプト（Windows）

```cmd
.\src\logic\modules\Mathematics\Haskell\build_haskell_dll.bat
```

### 方法3: 手動コマンドライン

#### Cabalを使用（推奨）
```bash
cd src\logic\modules\Mathematics\Haskell
cabal update
cabal build --ghc-options="-shared -fPIC -dynamic -O2" lib:haskell_arithmetic
```

#### GHCを直接使用
```bash
cd src\logic\modules\Mathematics\Haskell
ghc --make -shared -fPIC -dynamic ArithmeticFFI.hs -o haskell_arithmetic.dll -O2
```

## 💻 C/C++ からの呼び出し

### 1. ヘッダファイルをインクルード

```c
#include "haskell_arithmetic.h"
```

### 2. Pure版の使用例（C言語）

```c
#include <stdio.h>
#include "haskell_arithmetic.h"

int main() {
    float a = 10.5f;
    float b = 3.2f;
    
    // 加算
    float add_result = haskell_add_pure(a, b);
    printf("%.1f + %.1f = %.1f\n", a, b, add_result);
    
    // 減算
    float sub_result = haskell_subtract_pure(a, b);
    printf("%.1f - %.1f = %.1f\n", a, b, sub_result);
    
    // 乗算
    float mul_result = haskell_multiply_pure(a, b);
    printf("%.1f * %.1f = %.2f\n", a, b, mul_result);
    
    // 除算
    float div_result = haskell_divide_pure(a, b);
    printf("%.1f / %.1f = %.2f\n", a, b, div_result);
    
    return 0;
}
```

### 3. C++ ラッパークラスの使用例

```cpp
#include <iostream>
#include "haskell_arithmetic.h"

class HaskellArithmetic {
public:
    static float add(float a, float b) {
        return haskell_add_pure(a, b);
    }
    
    static float subtract(float a, float b) {
        return haskell_subtract_pure(a, b);
    }
    
    static float multiply(float a, float b) {
        return haskell_multiply_pure(a, b);
    }
    
    static float divide(float a, float b) {
        return haskell_divide_pure(a, b);
    }
};

int main() {
    float result = HaskellArithmetic::add(10.5f, 3.2f);
    std::cout << "Result: " << result << std::endl;
    
    // 複雑な計算
    float temp1 = HaskellArithmetic::multiply(result, 2.0f);
    float final = HaskellArithmetic::divide(temp1, 3.0f);
    std::cout << "Final: " << final << std::endl;
    
    return 0;
}
```

### 4. Pure版とIO版の違い

**Pure版（推奨）:**
```c
float haskell_add_pure(float a, float b);
// 直接計算結果を返す
// 高速でシンプル
// 副作用なし
```

**IO版:**
```c
float haskell_add(float a, float b);
// IO モナド内で計算を実行
// より厳密なHaskellの抽象化
```

ほとんどの場合、Pure版を使用することをお勧めします。

## 🔗 コンパイルと実行

### C プログラムのコンパイル

```bash
gcc -I. -o test_c.exe haskell_arithmetic_test.c ^
    -L./dll -lhaskell_arithmetic
```

### C++ プログラムのコンパイル

```bash
g++ -I. -o test_cpp.exe haskell_arithmetic_test.cpp ^
    -L./dll -lhaskell_arithmetic
```

### 実行

```bash
# DLLのパスを設定
set PATH=.\dll;%PATH%

# 実行
.\test_c.exe
.\test_cpp.exe
```

## 📊 サポートされる機能

| 機能 | C互換 | 推奨度 | 説明 |
|-----|-------|--------|------|
| add_pure | ✓ | ⭐⭐⭐ | Pure版加算 |
| subtract_pure | ✓ | ⭐⭐⭐ | Pure版減算 |
| multiply_pure | ✓ | ⭐⭐⭐ | Pure版乗算 |
| divide_pure | ✓ | ⭐⭐⭐ | Pure版除算 |
| add (IO) | ✓ | ⭐⭐ | IO版加算 |
| subtract (IO) | ✓ | ⭐⭐ | IO版減算 |
| multiply (IO) | ✓ | ⭐⭐ | IO版乗算 |
| divide (IO) | ✓ | ⭐⭐ | IO版除算 |

## 🧪 テスト実行

### 自動テスト（PowerShell）
```powershell
.\src\logic\modules\Mathematics\Haskell\build_haskell_dll.ps1 -RunTests
```

### 手動テスト
```bash
cd src\logic\modules\Mathematics\Haskell
# ビルド
ghc --make -shared -fPIC -dynamic ArithmeticFFI.hs -o haskell_arithmetic.dll -O2

# テストコンパイル
gcc -I. -o test_c.exe haskell_arithmetic_test.c
g++ -I. -o test_cpp.exe haskell_arithmetic_test.cpp

# テスト実行
set PATH=.\dll;%PATH%
.\test_c.exe
.\test_cpp.exe
```

**テストケース:**
- ✓ 基本的な加算
- ✓ 基本的な減算
- ✓ 基本的な乗算
- ✓ 基本的な除算
- ✓ 連鎖演算
- ✓ 複雑な式の計算
- ✓ ゼロ除算のハンドリング
- ✓ 浮動小数点精度確認

## ⚠️ トラブルシューティング

### 1. GHCが見つからない
```powershell
# インストール確認
ghc --version

# 見つからない場合
# https://www.haskell.org/ghcup/ からインストール
```

### 2. DLLが見つからない（実行時エラー）
```powershell
# DLL ディレクトリをPATHに追加
$env:PATH += ";$(pwd)\dll"

# または、同じディレクトリに配置
Copy-Item dll\haskell_arithmetic.dll .
```

### 3. コンパイルエラー
```bash
# 依存パッケージの確認
cabal build --verbose=0

# キャッシュをクリア
cabal clean

# 再度ビルド
cabal build
```

### 4. FFIコンパイラエラー
```bash
# GHCのバージョン確認
ghc --version

# 古い場合は更新
ghcup upgrade
```

### 5. 型のミスマッチ
- C側で `float` を使用していることを確認
- Haskell側で `CFloat` を使用していることを確認
- ポインタ操作はPure版では不要

## 📚 Haskell FFI の特徴

### 安全性
- **型安全**: Haskellの型チェッカーがC との境界を厳密に確認
- **メモリ安全**: Haskellのガベージコレクションにより自動メモリ管理
- **例外安全**: パニック時の適切なエラーハンドリング

### パフォーマンス
- **最適化**: -O2 フラグでコンパイル
- **ネイティブコード**: GHCがマシンコードに直接コンパイル
- **インライン化**: 小さな関数は自動的にインライン化

### 相互運用性
- **C規約**: CCALL規約により標準C関数と互換
- **型マッピング**: Haskell型とC型の自動変換
- **ネーム・マングリング**: BIND(C) により名前を保持

## 📖 参考資料

### Haskell FFI
- [Haskell FFI マニュアル](https://downloads.haskell.org/~ghc/latest/docs/html/users_guide/ffi-chap.html)
- [Haskell 98 FFI Addendum](https://haskell.org/ffi/)

### GHC
- [GHC ユーザーガイド](https://downloads.haskell.org/~ghc/latest/docs/html/users_guide/)
- [GHC 最適化フラグ](https://downloads.haskell.org/~ghc/latest/docs/html/users_guide/runtime_control.html)

### Cabal
- [Cabal ユーザーガイド](https://cabal.readthedocs.io/)

### MinGW-w64
- [MinGW-w64 公式サイト](https://www.mingw-w64.org/)
- [インストールガイド](https://www.mingw-w64.org/online-installer/)

## 🔄 Haskell FFI のライフサイクル

```
Haskell ソースコード (ArithmeticFFI.hs)
         ↓
    GHC コンパイラ
         ↓
   ネイティブコード生成
         ↓
 C インターフェース生成
         ↓
 DLL/SO ファイル生成
         ↓
 C/C++ プログラムからリンク
         ↓
   実行時に動的ロード
         ↓
   Haskell 関数実行
```

## 🎯 ベストプラクティス

1. **Pure版を使用する** - IO版は特殊な場合のみ
2. **float を一貫して使用** - double は避ける
3. **エラーハンドリング** - ゼロ除算などの境界条件を考慮
4. **パフォーマンス** - 本番環境では -O2 以上で最適化
5. **テストを充実させる** - C/C++ 側でも十分なテスト

## 📝 ライセンスと著作権

このプロジェクトの実装は MIT ライセンス下で提供されています。

---

**最終更新**: 2026-12-05
**作成者**: Copilot
**プロジェクト**: OgYtScriptC++
**言語**: Haskell + C/C++
