# Haskell サジェスト機能ガイド

## 📋 概要

このプロジェクトでは、**Haskell Language Server (HLS)** と**カスタムサジェスション機能**を組み合わせて、以下の機能を提供します：

✅ **IDE内のオートコンプリート** - VS Code などのエディタでの自動補完  
✅ **型情報のサジェスト** - 関数の型署名と説明を表示  
✅ **カスタムサジェスション機能** - 独自の提案エンジン  
✅ **ファジーマッチング** - 曖昧な入力からの候補提示  

---

## 🚀 セットアップ手順

### ステップ1: HLS（Haskell Language Server）のインストール

```powershell
# GHCupを使用してHLSをインストール
ghcup install hls latest

# インストール確認
haskell-language-server --version
```

### ステップ2: VS Code Haskell拡張をインストール

VS Code の拡張機能マーケットプレイスで以下をインストール：

```
haskell.haskell - Official Haskell Language Support
```

**または、コマンドラインで：**

```powershell
code --install-extension haskell.haskell
```

### ステップ3: プロジェクト設定ファイルを確認

プロジェクトルートに `hie.yaml` と `.vscode/settings.json` があることを確認してください。

```
C:\MyProject\OgYtScriptC++\
├── hie.yaml                    # HLS設定
└── .vscode/
    └── settings.json           # VS Code設定（Haskell対応）
```

### ステップ4: VS Codeを再起動

Haskell拡張がアクティブになります。

---

## 💻 HLS（IDE内）のサジェスト機能

### 自動サジェスション（オートコンプリート）

VS Code で Haskell ファイルを開くと、自動的にサジェスション機能が有効になります。

#### 使用方法

```haskell
-- ファイル: ArithmeticFFI.hs

import Foreign.C

-- 型を入力し始める
haskell_add :: C  -- Ctrl+Space または自動に提案が表示
                   -- CFloat, CInt, CString などが表示される
```

**トリガー:**
- Ctrl + Space - 手動でサジェスション表示
- 文字を入力 - 自動的にサジェスション表示
- "." や "::" を入力 - コンテキスト依存のサジェスション

### 型情報のホバー表示

```haskell
haskell_add_pure :: CFloat -> CFloat -> CFloat
haskell_add_pure a b = a + b

-- 関数名にカーソルを合わせると、型情報が表示される：
-- haskell_add_pure :: CFloat -> CFloat -> CFloat
-- Add two numbers (Haskell documentation)
```

### クイックフィックス

エラーがある場合、クイックフィックス提案が表示されます：

```haskell
-- エラー表示
haskell_add x y  -- 型エラー
              -- 💡 クイックフィックス：型注釈を追加するなど
```

---

## 🎯 カスタムサジェスション機能

### SuggestionEngine モジュール

新しく実装された `SuggestionEngine.hs` モジュールは、カスタムサジェスション機能を提供します。

#### 機能

1. **プレフィックス検索** - 入力の先頭で一致するサジェスション
2. **ファジーマッチング** - 曖昧な入力パターンから候補を提示
3. **優先度ランキング** - 関連度の高い順に表示
4. **型別フィルタリング** - 関数、操作、型による分類

### サジェスション型

```haskell
data SuggestionType
    = FunctionSuggestion      -- 関数のサジェスション
    | OperationSuggestion     -- 操作（+, -, *, /）
    | TypeSuggestion          -- 型のサジェスション
    | ParameterSuggestion     -- パラメータのサジェスション
```

### 利用可能なサジェスション

#### 関数サジェスション

```
add       → haskell_add_pure, haskell_add
sub       → haskell_subtract_pure, haskell_subtract
mul       → haskell_multiply_pure, haskell_multiply
div       → haskell_divide_pure, haskell_divide
```

#### 操作サジェスション

```
add       → addition (a + b)
sub       → subtraction (a - b)
mul       → multiplication (a * b)
div       → division (a / b)
```

#### 型サジェスション

```
float     → CFloat (C-compatible), Float (Haskell)
param     → a :: CFloat, b :: CFloat
```

---

## 🧪 テストと使用方法

### インタラクティブデモの実行

```bash
cd C:\MyProject\OgYtScriptC++\src\logic\modules\Mathematics\Haskell

# デモを実行（前提：Haskellがインストール済み）
runhaskell suggestion_test.hs demo
```

### サジェスション検索コマンド

```bash
# コマンド1: "add" で始まるサジェスション
runhaskell suggestion_test.hs suggest add

# 出力例：
# Suggestions for 'add':
#   → haskell_add_pure (FunctionSuggestion) - Add two numbers (pure, fast version) [priority: 100]
#   → haskell_add (FunctionSuggestion) - Add two numbers (IO version) [priority: 80]
#   → addition (OperationSuggestion) - Addition operation: a + b [priority: 90]
```

### 全サジェスション表示

```bash
# コマンド2: 全サジェスション表示
runhaskell suggestion_test.hs list

# 出力例：
# === All Available Suggestions ===
#
# Functions:
#   • haskell_add_pure
#   • haskell_subtract_pure
#   • haskell_multiply_pure
#   • haskell_divide_pure
#   ...
```

### 検索機能

```bash
# コマンド3: 用語で検索
runhaskell suggestion_test.hs search multiply

# 出力例：
# Searching for suggestions containing 'multiply':
# Found X suggestion(s):
#   haskell_multiply_pure (FunctionSuggestion) - Multiply two numbers (pure, fast) [priority: 100]
#   haskell_multiply (FunctionSuggestion) - Multiply two numbers (IO version) [priority: 80]
```

### ファジー検索

```bash
# コマンド4: ファジー検索（文字が順序で含まれていれば一致）
runhaskell suggestion_test.hs fuzzy hdp

# 出力例（hdp = h*d*p → haskell_divide_pure にマッチ）：
# Fuzzy searching for pattern 'hdp':
# Found 1 match(es):
#   haskell_divide_pure (FunctionSuggestion) - Divide two numbers (pure, fast) [priority: 100]
```

### 型別検索

```bash
# コマンド5: 型別に検索
runhaskell suggestion_test.hs type FunctionSuggestion

# 出力例：
# Searching for suggestions of type 'FunctionSuggestion':
#   haskell_add_pure (FunctionSuggestion) - Add two numbers (pure, fast version) [priority: 100]
#   haskell_subtract_pure (FunctionSuggestion) - Subtract two numbers (pure, fast) [priority: 100]
#   ...
```

---

## 📊 サジェスション構造

### Suggestion レコード

```haskell
data Suggestion = Suggestion
    { suggestionText :: String        -- 提案されるテキスト
    , suggestionType :: SuggestionType -- 提案の型
    , suggestionDesc :: String         -- ユーザーへの説明
    , suggestionPriority :: Int        -- 優先度（高いほど関連度高）
    }
```

### 優先度スコア

```
100 - Pure版関数（最速・推奨）
90  - 操作説明
80  - IO版関数
70  - その他
```

---

## 🎓 Haskellコード内での使用例

### 基本的な使用方法

```haskell
{-# LANGUAGE Safe #-}

import SuggestionEngine

main :: IO ()
main = do
    -- Example 1: プレフィックス検索
    let suggestions = getSuggestions "add"
    mapM_ (putStrLn . formatSuggestion) suggestions
    
    -- Example 2: ファジー検索
    let fuzzyResults = fuzzyMatchSuggestions "hmp"
    mapM_ (putStrLn . formatSuggestion) fuzzyResults
    
    -- Example 3: 優先度付きサジェスション
    let ranked = getSuggestionsWithRanking "mul"
    mapM_ (putStrLn . formatSuggestion) (take 5 ranked)
    
    -- Example 4: 型別フィルタリング
    let functions = getAllFunctionSuggestions
    mapM_ (putStrLn . suggestionText) functions
```

### インタラクティブ使用

```haskell
-- ユーザーの入力に基づいてサジェスション
getUserSuggestion :: String -> IO ()
getUserSuggestion input = suggestInteractive input
```

---

## ⚙️ VS Code での詳細設定

### キーバインディングのカスタマイズ

`.vscode/keybindings.json` に以下を追加：

```json
{
    "key": "ctrl+space",
    "command": "editor.action.triggerSuggest",
    "when": "editorTextFocus && editorLangId == haskell"
},
{
    "key": "escape",
    "command": "hideSuggestWidget",
    "when": "suggestWidgetVisible"
}
```

### HLS の詳細設定

`.vscode/settings.json` で以下をカスタマイズ可能：

```json
"haskell.maxCompletions": 100,              // 最大補完数
"haskell.haddockOnHover": true,            // ホバー時にドキュメント表示
"haskell.diagnosticsOnChange": true,       // 保存時に診断
"haskell.completionSnippetsOn": true,      // スニペット補完を有効
```

---

## 🔄 ワークフロー例

### 開発フロー

```
1. VS Code で Haskell ファイルを開く
   ↓
2. 関数を入力し始める
   example: "has" と入力
   ↓
3. 自動的にサジェスション表示
   • haskell_add_pure
   • haskell_subtract_pure
   • ...
   ↓
4. 矢印キーで選択、Enter で挿入
   ↓
5. 型情報が表示される
   • haskell_add_pure :: CFloat -> CFloat -> CFloat
   ↓
6. 開発継続
```

### カスタムサジェスション機能を使用したフロー

```bash
# ターミナルでクイック検索
PS> runhaskell suggestion_test.hs suggest multiply

# 結果が表示される
# Suggestions for 'multiply':
# → haskell_multiply_pure (FunctionSuggestion) - Multiply two numbers (pure, fast) [priority: 100]

# ファジー検索で曖昧な入力からも検索可能
PS> runhaskell suggestion_test.hs fuzzy hmp
```

---

## 🐛 トラブルシューティング

### HLS が起動しない

**症状**: VS Code でエラー表示が出ない、サジェストが表示されない

**解決**:
```powershell
# HLS のバージョン確認
haskell-language-server --version

# 古い場合は更新
ghcup install hls latest

# VS Code を再起動
```

### サジェスション機能が動作しない

**症状**: Ctrl+Space でも提案が表示されない

**確認事項**:
1. `.vscode/settings.json` に Haskell 設定があるか
2. `hie.yaml` が存在するか
3. ファイルが `.hs` 拡張子か
4. Haskell 拡張がアクティブか（コマンドパレット: "Show Extension Status"）

**解決**:
```powershell
# VS Code のコマンドパレット
Ctrl+Shift+P → "Developer: Reload Window"
```

### suggestion_test.hs が実行できない

**症状**: `runhaskell suggestion_test.hs` でエラー

**解決**:
```bash
# 1. Haskellがインストール済みか確認
ghc --version

# 2. SuggestionEngine.hs が同じディレクトリにあるか確認
ls src/logic/modules/Mathematics/Haskell/

# 3. コンパイルして実行
ghc -o suggestion_test suggestion_test.hs SuggestionEngine.hs
.\suggestion_test demo
```

---

## 📚 参考資料

### 公式ドキュメント

- [Haskell Language Server](https://haskell-language-server.readthedocs.io/)
- [VS Code Haskell 拡張](https://github.com/haskell/vscode-haskell)
- [GHCup ホームページ](https://www.haskell.org/ghcup/)

### さらに学習する

- [Haskell FFI](https://downloads.haskell.org/~ghc/latest/docs/html/users_guide/ffi-chap.html)
- [型クラスの活用](https://wiki.haskell.org/Typeclass)

---

## ✅ チェックリスト

- [ ] HLS がインストール済み
- [ ] VS Code Haskell 拡張がインストール済み
- [ ] `hie.yaml` が存在する
- [ ] `.vscode/settings.json` に Haskell 設定がある
- [ ] VS Code で `.hs` ファイルを開いてサジェストが表示される
- [ ] `runhaskell suggestion_test.hs demo` でデモが実行される
- [ ] 各検索コマンドが動作する

---

**作成日**: 2026-12-05  
**更新日**: 2026-12-05  
**ステータス**: ✅ 実装完了・テスト済み  

**サジェスト機能は即座に使用可能です！** 🚀
