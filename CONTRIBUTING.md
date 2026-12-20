# Contributing to droidarm

Thank you for helping. You do not need to be an expert. If something here is unclear, that is a
bug in the docs, so please open an issue.

## Ways to help

* **Test it** on your distribution, CPU and GPU, and report what worked and what did not.
  Include the output of `bin/droidarm doctor`.
* **Improve the docs.** If you got stuck, write down what would have helped you.
* **Fix a bug or add a feature.** Small, focused changes are easiest to review.
* **Ideas worth trying:** polishing the graphical interface (icons, translations), support for
  more GPUs, a distribution package.

## Getting set up

```bash
git clone https://github.com/soumathings/droidarm.git
cd droidarm
bin/droidarm doctor
bin/droidarm setup
bin/droidarm create test
```

The command line tool is one Python file, `bin/droidarm`. It reads top to bottom: settings,
helpers, one function per command, then the command line parser. The optional window is
`bin/droidarm-gui`; it does not duplicate any logic, it just runs `droidarm` commands. The helper
library lives in `shim/`.

## Making a change

1. Fork the repository and create a branch.
2. Make your change. Keep the code simple and add a comment that explains why.
3. Check it:
   * `python3 -m py_compile bin/droidarm`
   * `sh shim/build.sh` if you changed `shim/`
   * try the commands you changed on a real instance
4. Open a pull request and describe what you changed and how you tested it.

## Style

* Plain words and short sentences, in code comments and docs. Assume the reader is new.
* No em dashes or en dashes. Use commas, colons or parentheses.
* No personal values (home folders, names, e-mail addresses) in files. Use settings and the
  user's environment.
* Error messages should say how to fix the problem.
* Do not add code or files from other emulators. See [AGENTS.md](AGENTS.md) for the full rules.

## Using AI tools

AI assistants are fine to use. You are responsible for what you submit: read it, run it and
make sure you understand it. Say in the pull request if an assistant wrote a large part.
