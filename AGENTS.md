# Instructions for AI coding agents

Read this before changing anything in this repository. Humans contributing by hand should read
[CONTRIBUTING.md](CONTRIBUTING.md) instead, though these rules are good for everyone.

## Project in one paragraph

droidarm runs Android 13 in containers on Linux, makes ARM-only apps work, and supports several
instances. The main program is `bin/droidarm` (Python, standard library only). The optional
window is `bin/droidarm-gui` (Python with GTK4 and libadwaita); it only runs `droidarm` commands
and must never duplicate their logic. The helper library is in `shim/` (C, built with the host
gcc). Docs are in `README.md` and `docs/`.

## Rules

1. **Commit identity.** Commits in this repository are made only as the repository owner
   (`soumathings`). Never change the git author or committer, never use another identity, and
   never rewrite history that has been pushed.
2. **No co-authorship trailers.** Do not add `Co-Authored-By` or any similar trailer to commits
   or pull requests. AI assistance is disclosed once, in the "AI disclosure" section of
   `README.md`. Keep that section accurate if the way AI is used changes.
3. **Do not push or publish** unless the maintainer asks you to in this session.
4. **No em dashes or en dashes** in any file (code, comments, docs, commit messages). Use a
   comma, a colon, parentheses or a new sentence.
5. **No hard coded personal values.** No home folders, user names, e-mail addresses, passwords,
   tokens or machine names in code or docs. Put tunable values in the "Settings" block at the
   top of `bin/droidarm` with a comment, and derive paths from the user's environment.
6. **Write for beginners.** Plain words, short sentences, a comment that explains why (not only
   what), and an exact command the reader can copy. Error messages must say how to fix the
   problem. Explain jargon the first time it appears.
7. **Keep the scope neutral.** Describe the project as a way to run Android apps on Linux with
   several instances and broad app compatibility. Do not name specific third party apps in the
   repository. Studying how other emulators behave may be mentioned in the credits.
8. **Original code only.** Do not add code, binaries or extracted files from BlueStacks, Intel
   or any other vendor. Third party files must be small, have a clear license and be listed in
   the credits or in `shim/third_party/README.md`. Downloads happen at setup time and must be
   checked against a pinned hash.
9. **Do not add detection or attestation bypasses** (for example faking Play Integrity
   results). The goal is compatibility, not defeating security checks.
10. **Safety defaults.** adb must stay bound to `127.0.0.1`. Never ask for or store the user's
    password. Deleting files must stay limited to the tool's own data folder.

## Before you finish a change

* `python3 -m py_compile bin/droidarm` passes and `bin/droidarm --help` works.
* If you touched `shim/`, run `sh shim/build.sh` and check that it builds.
* If you touched `bin/droidarm-gui`, run it and look at the result. Do not take screenshots of
  the whole desktop (they can show private things); render only the app's own window.
* If you touched instance handling, test `create`, `list`, `stop`, `start` and `remove` on a
  real instance and say in your summary what you did and did not test.
* Update `README.md` or `docs/` when behaviour changes.
* Search the repository for dash characters and personal values before committing.
