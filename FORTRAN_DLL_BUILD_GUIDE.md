# Fortran DLL ビルドガイド

## 概要
このプロジェクトでは、Fortranで作成した足し算関数をDLLとしてコンパイルし、C言語から呼び出します。

## ファイル構成
- `src/logic/modules/Mathematics/Fortran/FORTRAN_ADD.f90` - Fortran ソースコード
- `src\logic\modules\Mathematics\Fortran\fortran_add_caller.c` - C言語 呼び出しサンプル
- `src\logic\modules\Mathematics\Fortran\build_fortran_dll.bat` - ビルドスクリプト（Windows用）

## 必要なツール

Fortranコンパイラをインストールする必要があります。以下のいずれかを選択してください：

### オプション1: MinGW-w64 (推奨・無料)
1. https://www.mingw-w64.org/ にアクセス
2. "Downloads" から最新バージョンをダウンロード
3. インストール時に Fortran を含める
4. インストール後、PATHに追加

```
# PowerShellで確認
gfortran --version
```

### オプション2: Intel Fortran Compiler (有料・高性能)
1. https://www.intel.com/content/www/en/us/developer/tools/oneapi/fortran-compiler.html#gs.rsqgg3
2. Intel OneAPI Basekit をインストール
3. 環境変数を設定

```
# PowerShellで確認
ifort --version
```

## ビルド手順

### 方法1: バッチスクリプトを使用
```bash
cd C:\MyProject\OgYtScriptC++
.\src\logic\modules\Mathematics\Fortran\build_fortran_dll.bat
```

### 方法2: 手動コンパイル（gfortran）
```bash
gfortran -shared -fPIC -o dll\fortran_add.dll src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90
```

### 方法3: 手動コンパイル（ifort）
```bash
ifort /dll /o "dll\fortran_add.dll" src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90
```

## C言語からの呼び出し

### コンパイル方法1: GCC を使用
```bash
gcc -o fortran_add_caller.exe src\logic\modules\Mathematics\Fortran\fortran_add_caller.c -L./dll -lfortran_add
```

### コンパイル方法2: 動的リンクの場合
```bash
gcc -o fortran_add_caller.exe src\logic\modules\Mathematics\Fortran\fortran_add_caller.c
# 実行時に dll\fortran_add.dll が必要
```

### 実行
```bash
.\fortran_add_caller.exe
```

## 利用可能な関数

### Subroutine版（結果をポインタで返す）
```c
void fortran_add(float *a, float *b, float *result);
```

**使用例:**
```c
float a = 10.5f;
float b = 20.3f;
float result = 0.0f;
fortran_add(&a, &b, &result);
printf("Result: %f\n", result);
```

### Function版（結果を戻り値で返す）
```c
float fortran_add_func(float *a, float *b);
```

**使用例:**
```c
float a = 10.5f;
float b = 20.3f;
float result = fortran_add_func(&a, &b);
printf("Result: %f\n", result);
```

## トラブルシューティング

### エラー: gfortran/ifort が見つからない
- インストールが完了していない可能性があります
- PATHが正しく設定されているか確認してください
- PowerShellを再起動してから実行してください

### エラー: DLLが見つからない（実行時）
- DLLのパスが正しいか確認してください
- 環境変数 `PATH` に dll ディレクトリを追加してください

### エラー: シンボルが解決できない
- DLLが正しくコンパイルされたか確認してください
- Fortran と C のインターフェースが一致しているか確認してください

## 動的リンクライブラリ（DLL）の生成オプション

### gfortran での DLL 生成
```bash
# 32-bit
gfortran -shared -m32 -o dll\fortran_add.dll src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90

# 64-bit
gfortran -shared -m64 -o dll\fortran_add.dll src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90
```

### Intel Fortran での DLL 生成
```bash
ifort /dll /architecture:AVX2 /o "dll\fortran_add.dll" src\logic\modules\Mathematics\Fortran\FORTRAN_ADD.f90
```

## 参考資料

- Fortran ISO_C_BINDING: https://gcc.gnu.org/onlinedocs/gfortran/ISO_Binding.html
- gfortran ドキュメント: https://gcc.gnu.org/onlinedocs/gfortran/
- MinGW-w64: https://www.mingw-w64.org/

---

**作成日**: 2026-11-29
