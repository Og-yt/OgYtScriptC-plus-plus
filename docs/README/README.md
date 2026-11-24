# OgYtScriptC++ 説明書

Flaskで動作するローカル説明書です。初回のみConda環境を作成します。

```powershell
cd C:\MyProject\OgYtScriptC++\docs\README
conda env create -f environment.yml
conda activate ogyt_env
python app.py
```

ブラウザーで <http://127.0.0.1:5000> を開きます。終了するときはサーバーを起動した端末で `Ctrl+C` を押し、その後 `conda deactivate` を実行します。次回は `conda activate ogyt_env` の後に `python app.py` を実行してください。

`ogytMath.py` などのPythonファイルを保存すると、サーバーが自動で再起動して変更が反映されます。

環境定義を更新した場合は、環境を有効化してから次のコマンドを実行します。

```powershell
conda env update -f environment.yml --prune
```

`conda` コマンドが見つからない場合は、Miniforge Promptを使うか、Miniforgeのインストール後に `conda init powershell` を実行してPowerShellを再起動してください。PowerShellから「スクリプトの実行が無効」と表示された場合は、ユーザー単位で次を設定してからPowerShellを再起動します。

```powershell
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser
```

`RemoteSigned` はローカルスクリプトを許可し、インターネットから取得したスクリプトには署名を要求します。実行ポリシーを変更したくない場合は、Miniforge Promptを使用してください。

Flaskの開発サーバーはこのPC内から説明書を見るためのものです。外部公開には使用しないでください。
