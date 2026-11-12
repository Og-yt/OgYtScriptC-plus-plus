# Project Commit Command

This VS Code extension adds the `Project: Commit All Changes` command. It stages
all changes in the configured Git repository and commits them with the message
you enter.

## Run it in VS Code

1. Open this `extension` folder (`C:\MyProject\TransCompilerEditor\extension`)
   in VS Code.
2. In the integrated terminal, run `npm install`.
3. Press `F5` to open an Extension Development Host.
4. In that new window, press `Ctrl+Shift+P`, run
   `Project: Commit All Changes`, and enter a commit message.

The default repository is `C:\MyProject\TransCompilerEditor`. To change it,
set `projectCommit.repositoryPath` in VS Code settings to the absolute path of a
Git repository root.

The command runs `git add -A`, so it stages every change in that repository
before committing.
