# Arch Linux package

`PKGBUILD` builds the package `droidarm-git`. It always builds the newest commit on GitHub, and
its version looks like `r12.a1b2c3d` (the number of commits, then the short commit id).

## Build and install

```bash
cd packaging/arch
makepkg -si
```

`-s` installs missing build tools, `-i` installs the finished package. You will be asked for your
password by `sudo` (that is pacman, not droidarm).

If you only want the package file, run `makepkg` and install it later with
`sudo pacman -U droidarm-git-*.pkg.tar.zst`.

## What gets installed

| Path | What |
|---|---|
| `/usr/bin/droidarm`, `/usr/bin/droidarm-gui` | The commands (links into `/usr/lib/droidarm`) |
| `/usr/lib/droidarm/` | The program and the `shim/` sources, kept together |
| `/usr/share/applications/io.github.soumathings.droidarm.desktop` | The application menu entry |
| `/usr/share/icons/hicolor/` | The droidarm icon |
| `/usr/share/doc/droidarm/` | The documentation |

Your instances and the Android image are not part of the package. They live in your own home
folder, in `~/.local/share/droidarm`, so removing the package does not delete them.

## Dependencies

Required: `python podman android-tools scrcpy gcc sudo`. The graphical interface also needs the
optional packages `python-gobject libadwaita polkit`. `gcc` is needed when you run
`droidarm setup`, because it builds a small helper library on your PC.

## For maintainers

* Test a change to the PKGBUILD in a scratch folder, so the build files do not end up in the
  repository: copy `PKGBUILD` there and run `makepkg -f`.
* To publish on the AUR, copy `PKGBUILD` into a clone of the AUR repository for `droidarm-git`,
  run `makepkg --printsrcinfo > .SRCINFO`, and commit both files.
* When the project gets release tags, a second package called `droidarm` can build from a tag
  instead of the latest commit.
