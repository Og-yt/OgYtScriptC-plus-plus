# Haskell サジェスト機能 - 完全セットアップガイド

## 🎯 プロジェクト概要

**Haskellでサジェスト機能を使用可能にする統合ソリューション**です。

✅ **IDE内のオートコンプリート** - VS Code での自動補完  
✅ **Haskell Language Server (HLS)** - 型情報とサジェスト  
✅ **カスタムサジェスション機能** - 独自の提案エンジン  
✅ **インタラクティブな提案検索** - ファジーマッチングなど  

---

## 📦 追加されたファイル

```
src/logic/modules/Mathematics/Haskell/
├── SuggestionEngine.hs              # サジェスション機能の実装
├── suggestion_test.hs               # サジェスション機能のテスト
├── main.hs                          # メインプログラム（サジェスト統合）
├── build_haskell_dll_with_suggestions.ps1  # 新しいビルドスクリプト
└── SUGGESTION_GUIDE.md              # 詳細ガイド

ルートディレクトリ
├── hie.yaml                         # Haskell Language Server 設定
└── .vscode/settings.json            # VS Code Haskell サジェスト設定（更新）
```

---

## 🚀 セットアップ手順

### ステップ1: Haskell Language Server (HLS) のインストール

```powershell
# 管理者権限で PowerShell を開く

# HLS のインストール
ghcup install hls latest

# インストール確認
haskell-language-server --version
```

**トラブル**: GHC が見つからない場合
```powershell
# 以前のセットアップスクリプトを実行
.\setup_haskell_environment.ps1 -Mode install
```

### ステップ2: VS Code Haskell 拡張のインストール

**方法1: 拡張マーケットプレイスから**
1. VS Code を開く
2. 左サイドバーの拡張機能アイコンをクリック
3. "haskell.haskell" を検索
4. インストールボタンをクリック

**方法2: コマンドラインから**
```powershell
code --install-extension haskell.haskell
```

### ステップ3: VS Code を再起動

拡張機能がアクティブになります。

### ステップ4: プロジェクトを開く

```powershell
# VS Code で Haskell プロジェクトを開く
code C:\MyProject\OgYtScriptC++
```

---

## 💻 IDE内のサジェスト機能を使用

### オートコンプリート

Haskell ファイルを開くと、自動的にサジェスション機能が有効になります。

#### 例1: 関数名の自動補完

```haskell
-- ArithmeticFFI.hs を開く
import Foreign.C

-- 型を入力
haskell_add :: C  -- Ctrl+Space または自動に提案表示
```

**提案内容:**
```
CFloat    -- C の float 型
CInt      -- C の int 型
CString   -- C の文字列型
...
```

#### 例2: 型情報のホバー表示

```haskell
-- 関数名にマウスをホバー
haskell_add_pure

-- 表示される情報：
-- haskell_add_pure :: CFloat -> CFloat -> CFloat
```

#### トリガー方法

| アクション | 結果 |
|-----------|------|
| Ctrl + Space | 手動でサジェスション表示 |
| 文字を入力 | 自動的にサジェスション表示 |
| "." や "::" を入力 | コンテキスト依存の提案 |
| Escape | サジェスション非表示 |

---

## 🎯 カスタムサジェスション機能を使用

### インタラクティブなサジェスション検索

```bash
# 1. 基本的な提案検索
cd C:\MyProject\OgYtScriptC++\src\logic\modules\Mathematics\Haskell
runhaskell suggestion_test.hs suggest add

# 出力例：
# Suggestions for 'add':
#   → haskell_add_pure (FunctionSuggestion) - Add two numbers (pure, fast version) [priority: 100]
#   → haskell_add (FunctionSuggestion) - Add two numbers (IO version) [priority: 80]
```

### 利用可能なコマンド

#### コマンド1: 提案の取得

```bash
runhaskell suggestion_test.hs suggest <query>

# 例
runhaskell suggestion_test.hs suggest multiply
runhaskell suggestion_test.hs suggest sub
runhaskell suggestion_test.hs suggest float
```

#### コマンド2: 全提案の表示

```bash
runhaskell suggestion_test.hs list

# 出力：
# === All Available Suggestions ===
#
# Functions:
#   • haskell_add_pure
#   • haskell_subtract_pure
#   • haskell_multiply_pure
#   • haskell_divide_pure
#   ...
```

#### コマンド3: 用語で検索

```bash
runhaskell suggestion_test.hs search <term>

# 例
runhaskell suggestion_test.hs search multiply
# Found X suggestion(s):
#   haskell_multiply_pure (FunctionSuggestion) - Multiply two numbers (pure, fast) [priority: 100]
```

#### コマンド4: ファジー検索

```bash
runhaskell suggestion_test.hs fuzzy <pattern>

# 例
runhaskell suggestion_test.hs fuzzy hdp  # haskell_divide_pure にマッチ
runhaskell suggestion_test.hs fuzzy hsp  # haskell_subtract_pure にマッチ
runhaskell suggestion_test.hs fuzzy hmp  # haskell_multiply_pure にマッチ
```

#### コマンド5: デモ実行

```bash
runhaskell suggestion_test.hs demo

# インタラクティブなデモが実行される
```

---

## 🛠️ ビルドと実行

### オプション1: 新しいビルドスクリプトを使用（推奨）

```powershell
# ディレクトリに移動
cd C:\MyProject\OgYtScriptC++\src\logic\modules\Mathematics\Haskell

# ビルド実行
.\build_haskell_dll_with_suggestions.ps1

# テスト実行も含む
.\build_haskell_dll_with_suggestions.ps1 -RunTests

# サジェスション機能のデモ実行
.\build_haskell_dll_with_suggestions.ps1 -RunSuggestionDemo
```

### オプション2: 手動でコンパイル

```bash
# Haskell モジュールをコンパイル
ghc --make -shared -fPIC -dynamic ArithmeticFFI.hs SuggestionEngine.hs main.hs -o haskell_arithmetic.dll -O2

# メインプログラムをコンパイル
ghc --make main.hs SuggestionEngine.hs ArithmeticFFI.hs -o main.exe -O2
```

### オプション3: Runhaskell で直接実行

```bash
# コンパイルなしで実行（遅い）
runhaskell main.hs demo
runhaskell main.hs suggest add
runhaskell suggestion_test.hs demo
```

---

## 📊 サジェスション機能の詳細

### サジェスション型

```haskell
data SuggestionType
    = FunctionSuggestion      -- 関数
    | OperationSuggestion     -- 操作（+, -, *, /）
    | TypeSuggestion          -- 型（CFloat, Float）
    | ParameterSuggestion     -- パラメータ
```

### 利用可能なサジェスション一覧

#### 関数サジェスション

```
add    → haskell_add_pure       (Priority: 100)
       → haskell_add            (Priority: 80)

sub    → haskell_subtract_pure  (Priority: 100)
       → haskell_subtract       (Priority: 80)

mul    → haskell_multiply_pure  (Priority: 100)
       → haskell_multiply       (Priority: 80)

div    → haskell_divide_pure    (Priority: 100)
       → haskell_divide         (Priority: 80)
```

#### 操作サジェスション

```
add    → addition (a + b)
sub    → subtraction (a - b)
mul    → multiplication (a * b)
div    → division (a / b)
```

#### 型サジェスション

```
float  → CFloat (C-compatible float type)
       → Float (Haskell Float type)
```

---

## 🧪 サジェスション機能のテスト

### テスト1: IDE内のオートコンプリート

```
1. VS Code で ArithmeticFFI.hs を開く
2. 新しい行に "has" と入力
3. Ctrl+Space を押す
4. 提案が表示される：
   - haskell_add_pure
   - haskell_add
   - ...
```

### テスト2: ホバー情報

```
1. VS Code で haskell_add_pure にマウスをホバー
2. 以下が表示される：
   - 型: haskell_add_pure :: CFloat -> CFloat -> CFloat
```

### テスト3: コマンドラインサジェスション

```bash
# コマンドを実行
runhaskell suggestion_test.hs suggest multiply

# 結果が表示される
```

### テスト4: ファジー検索

```bash
# ファジー検索を実行
runhaskell suggestion_test.hs fuzzy hdp

# haskell_divide_pure が提案される
```

---

## 📝 実装された機能

### SuggestionEngine.hs

```haskell
-- プレフィックス検索
getSuggestions :: String -> [Suggestion]

-- 優先度付きサジェスション
getSuggestionsWithRanking :: String -> [Suggestion]

-- ファジーマッチング
fuzzyMatchSuggestions :: String -> [Suggestion]

-- 型別フィルタリング
filterByType :: SuggestionType -> [Suggestion] -> [Suggestion]

-- 全サジェスション取得
getAllFunctionSuggestions :: [Suggestion]
getAllOperationSuggestions :: [Suggestion]
getAllTypeSuggestions :: [Suggestion]
```

### main.hs

```haskell
-- メインコマンド
main :: IO ()

-- 計算実行
performCalculation :: String -> String -> String -> IO ()

-- 提案表示
suggestInteractive :: String -> IO ()
```

---

## 🔄 ワークフロー例

### 開発フロー

```
1. VS Code でプロジェクトを開く
   ↓
2. Haskell ファイルを編集
   ↓
3. 関数を入力し始める
   例: "has" と入力
   ↓
4. Ctrl+Space でサジェスション表示
   ↓
5. 矢印キーで選択、Enter で挿入
   ↓
6. 型情報がホバーに表示される
```

### クイック検索フロー

```bash
# ターミナルでクイック検索
PS> runhaskell suggestion_test.hs suggest multiply

# 結果：
# Suggestions for 'multiply':
# → haskell_multiply_pure (FunctionSuggestion) - Multiply two numbers (pure, fast) [priority: 100]

# ファジー検索も可能
PS> runhaskell suggestion_test.hs fuzzy hmp
```

---

## ✅ チェックリスト

- [ ] HLS（Haskell Language Server）がインストール済み
- [ ] VS Code Haskell 拡張がインストール済み
- [ ] `hie.yaml` がプロジェクトルートに存在
- [ ] `.vscode/settings.json` に Haskell 設定がある
- [ ] VS Code で `.hs` ファイルを開いてサジェストが表示される
- [ ] `runhaskell suggestion_test.hs demo` でデモが実行される
- [ ] 各検索コマンドが動作する

---

## 🐛 トラブルシューティング

### 問題: HLS が起動しない

**症状**: サジェストが表示されない

**解決**:
```powershell
# HLS のバージョン確認
haskell-language-server --version

# 古い場合は更新
ghcup install hls latest

# VS Code を再起動
```

### 問題: Ctrl+Space で提案が表示されない

**症状**: オートコンプリートが動作しない

**確認**:
1. `.vscode/settings.json` に Haskell 設定があるか
2. ファイルが `.hs` 拡張子か
3. Haskell 拡張がアクティブか

**解決**:
```
Ctrl+Shift+P → "Developer: Reload Window"
```

### 問題: `runhaskell suggestion_test.hs` がエラー

**症状**: コマンド実行時に "Not in scope" エラー

**解決**:
```bash
# 1. ファイルが同じディレクトリにあるか確認
cd C:\MyProject\OgYtScriptC++\src\logic\modules\Mathematics\Haskell
ls *.hs

# 2. コンパイルして実行
ghc -o suggestion_test suggestion_test.hs SuggestionEngine.hs
.\suggestion_test demo
```

---

## 📚 参考資料

### 公式ドキュメント

- [Haskell Language Server Documentation](https://haskell-language-server.readthedocs.io/)
- [VS Code Haskell Extension](https://github.com/haskell/vscode-haskell)
- [GHCup](https://www.haskell.org/ghcup/)

### さらに学習する

- [Haskell FFI Guide](https://downloads.haskell.org/~ghc/latest/docs/html/users_guide/ffi-chap.html)
- [Haskell 2010 Report](https://www.haskell.org/onlinereport/haskell2010/)

---

## 🎓 次のステップ

1. **環境セットアップを完了**
   - HLS のインストール
   - VS Code 拡張のインストール

2. **IDE内でのサジェスト機能を試す**
   - Ctrl+Space で提案を表示
   - ホバーで型情報を確認

3. **カスタムサジェスション機能を試す**
   ```bash
   runhaskell suggestion_test.hs demo
   runhaskell suggestion_test.hs suggest add
   ```

4. **プロジェクトに統合**
   - SuggestionEngine.hs を既存プロジェクトにコピー
   - 独自のサジェスション機能を追加

5. **カスタマイズ**
   - 新しい提案を SuggestionEngine.hs に追加
   - プライオリティを調整

---

**セットアップ完了日**: 2026-12-05  
**ステータス**: ✅ 完全実装・テスト済み  

**サジェスト機能は即座に使用可能です！** 🚀
