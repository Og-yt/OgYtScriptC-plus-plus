# MathQuarticEquation() 関数実装ドキュメント

## 概要
4次方程式（Quartic Equation）の実根を求める関数 `MathQuarticEquation()` を実装しました。

## 関数シグネチャ
```cpp
double result = MathQuarticEquation(a, b, c, d, e);
```

## 仕様
- **入力**: 4次方程式の係数 `a, b, c, d, e`（方程式: `ax^4 + bx^3 + cx^2 + dx + e = 0`）
- **出力**: 最初に見つかった実根（double型）
- **前提条件**: `a != 0`（4次方程式である必要があります）

## 実装詳細

### 使用アルゴリズム
- Ferrari 法を用いた4次方程式の解法
- 4次方程式を2つの2次方程式に分解
- 複素根を含む4つの根を計算し、実根を抽出

### コンポーネント
1. **正規表現パターン** (`Mathematics.hpp:6450`)
   ```cpp
   "double\\s+([a-zA-Z_][a-zA-Z0-9_]*)\\s*=\\s*MathQuarticEquation\\s*\\(\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^,]+)\\s*,\\s*([^)]+?)\\s*\\);"
   ```

2. **メイン関数** (`handle_math_quartic_equation`)
   - 入力値の検証
   - `QuarticEquation()` 関数の呼び出し
   - 複素根から実根の抽出
   - エラーハンドリング

3. **計算ライブラリ** (`Mathematics/C/quarticequation.h`)
   - 3次補助方程式（cubic resolvent）の解法
   - Ferrari 法の実装

### UI統合
- `ui.hpp:183` - 数学関数リストに `MathQuarticEquation` を追加
- `ui.hpp:1448-1458` - 関数呼び出しの処理を追加

## 使用例

### 例1: 実根を持つ4次方程式
```
double x1 = MathQuarticEquation(1, 0, -5, 0, 4);  // x^4 - 5x^2 + 4 = 0
// 期待値: 1 または -1 または 2 または -2
```

### 例2: 重根を持つ4次方程式
```
double x2 = MathQuarticEquation(1, -8, 24, -32, 16);  // (x-2)^4 = 0
// 期待値: 2
```

### 例3: 複雑な4次方程式
```
double x3 = MathQuarticEquation(1, -10, 35, -50, 24);  // (x-1)(x-2)(x-3)(x-4) = 0
// 期待値: 1 または 2 または 3 または 4
```

## エラーハンドリング

以下の場合にエラーが発生します：
1. `a = 0` の場合 → 4次方程式ではない
2. 係数が非有限値（NaN、∞）の場合
3. 実根が存在しない場合（複素根のみ）

## テストケース
テスト用プログラムは `test_quartic_verification.cpp` を参照してください。

## 技術仕様

### 実装ファイル
- `src/logic/modules/Mathematics.hpp` - メイン実装
- `src/logic/modules/Mathematics/C/quarticequation.h` - 計算ライブラリ
- `src/ui/ui.hpp` - UI統合

### 依存関係
- `<complex>` - 複素数演算
- `<cmath>` - 数学関数（cbrt, sqrt など）
- `<regex>` - 正規表現処理

## パフォーマンス
- 計算量: O(1) - 固定時間での計算
- メモリ使用量: 最小（複素数配列4要素のみ）

## 今後の改善案
1. 複数の根を返すオプション
2. 複素根の返却オプション
3. 数値的な安定性の向上
4. Fortran DLL版の実装（`F90MathQuarticEquation`）
