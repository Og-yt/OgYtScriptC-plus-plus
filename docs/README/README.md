# OgYtScriptC++ Documentation

This is a local documentation system powered by Flask. You will need to create a Conda environment—this only needs to be done once.

```powershell
cd C:\MyProject\OgYtScriptC++\docs\README
conda env create -f environment.yml
conda activate ogyt_env
python app.py
```

Open <http://127.0.0.1:5000> in your web browser. To shut down, press `Ctrl+C` in the terminal where the server is running, then execute `conda deactivate`. For subsequent sessions, simply run `conda activate ogyt_env` followed by `python app.py`.

If you save changes to Python files (such as `ogytMath.py`), the server will automatically restart to reflect those updates.

If you update the environment definition, activate the environment and run the following command:

```powershell
conda env update -f environment.yml --prune
```

If the `conda` command is not found, please use the "Miniforge Prompt," or—after installing Miniforge—run `conda init powershell` and restart PowerShell. If PowerShell displays an error stating that "script execution is disabled," run the following command (scoped to the current user) and then restart PowerShell:

```powershell
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser
```

The `RemoteSigned` policy allows local scripts to run while requiring a digital signature for scripts downloaded from the internet. If you prefer not to change your execution policy, please use the Miniforge Prompt instead.

The Flask development server is intended solely for viewing the documentation from within this PC. Do not use it for public-facing deployment.