import * as vscode from "vscode";
import { execFile } from "child_process";
import { promisify } from "util";
import { resolve } from "path";

const execFileAsync = promisify(execFile);
const DEFAULT_REPOSITORY_PATH = "C:\\MyProject\\TransCompilerEditor";

async function git(repositoryPath: string, ...args: string[]) {
    return execFileAsync("git", args, {
        cwd: repositoryPath,
        windowsHide: true
    });
}

function getErrorMessage(error: unknown): string {
    if (error instanceof Error) {
        if ("stderr" in error && typeof error.stderr === "string" && error.stderr.trim()) {
            return error.stderr.trim();
        }
        return error.message;
    }
    return String(error);
}

export function activate(context: vscode.ExtensionContext) {
    const command = vscode.commands.registerCommand("project.commit", async () => {
        const input = await vscode.window.showInputBox({
            prompt: 'project commit "message"',
            placeHolder: "例: Update NetworkAPI"
        });

        if (input === undefined) {
            return;
        }

        const message = input.trim();
        if (!message) {
            void vscode.window.showErrorMessage("コミットメッセージが空です。");
            return;
        }

        const repositoryPath = vscode.workspace
            .getConfiguration("projectCommit")
            .get<string>("repositoryPath", DEFAULT_REPOSITORY_PATH)
            .trim();

        if (!repositoryPath) {
            void vscode.window.showErrorMessage("Gitリポジトリのパスが設定されていません。");
            return;
        }

        try {
            const { stdout } = await git(repositoryPath, "rev-parse", "--show-toplevel");
            const root = resolve(stdout.trim());
            const expected = resolve(repositoryPath);

            if (root.toLowerCase() !== expected.toLowerCase()) {
                throw new Error("指定フォルダーはGitリポジトリのルートではありません。");
            }

            await git(repositoryPath, "add", "-A");

            const { stdout: changes } = await git(
                repositoryPath,
                "diff",
                "--cached",
                "--name-only"
            );

            if (!changes.trim()) {
                void vscode.window.showInformationMessage("コミットする変更はありません。");
                return;
            }

            await git(repositoryPath, "commit", "-m", message);
            void vscode.window.showInformationMessage(`Commit successful: ${message}`);
        } catch (error) {
            void vscode.window.showErrorMessage(`Commit failed: ${getErrorMessage(error)}`);
        }
    });

    context.subscriptions.push(command);
}

export function deactivate() {}