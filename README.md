# droidarm

Run Android apps on Linux, including apps that only ship ARM code, with several independent
Android instances side by side.

droidarm is a small command line tool plus a tiny helper library. It starts Android 13 inside
containers and makes it look like a normal ARM phone to the apps and app stores inside. It is
an open alternative to the "ARM mode" of Windows Android emulators such as BlueStacks, for people who
would rather not reboot into Windows just to run an app.

## What you get

* **ARM apps run on a normal PC.** The Play Store hands out the ARM version of apps, and a
  translator runs that code on your Intel or AMD processor.
* **Wider app compatibility.** Apps that look at what kind of device they run on see an ARM
  device, like they do in BlueStacks' ARM mode.
* **Several instances.** Each one has its own apps, accounts and data folder.
* **GPU acceleration** when you have an AMD or Intel GPU (or the open source `nouveau` driver
  for NVIDIA).
* **Google Play Store** and Play Services included.
* **Beginner friendly.** `droidarm doctor` tells you what is missing and how to fix it, and there
  is a simple window with buttons if you prefer not to use a terminal.

## Before you start

You need a 64-bit Intel or AMD PC running Linux, with:

| You need | Why | Install on Arch / CachyOS / Manjaro |
|---|---|---|
| `podman` | runs the containers | `sudo pacman -S podman` |
| `adb` | talks to Android | `sudo pacman -S android-tools` |
| `scrcpy` | shows the Android screen in a window | `sudo pacman -S scrcpy` |
| `gcc` | builds the small helper library | `sudo pacman -S gcc` |
| a kernel with Android `binder` support | Android needs it | see [troubleshooting](docs/TROUBLESHOOTING.md) |

On other distributions use the same package names with your package manager (for example
`apt install podman adb scrcpy gcc` on Debian or Ubuntu).

Not sure what you have? Run `bin/droidarm doctor` after step 1 below. It checks everything and
prints the fix for each problem.

## Install on Arch Linux (optional)

On Arch, CachyOS, Manjaro and similar, you can install droidarm as a normal package instead of
running it from a folder:

```bash
git clone https://github.com/soumathings/droidarm.git
cd droidarm/packaging/arch
makepkg -si
```

This builds and installs the package `droidarm-git`. It puts `droidarm` and `droidarm-gui` on
your `PATH` and adds droidarm to your application menu. After that, type `droidarm` instead of
`bin/droidarm` in the commands below. To remove it later: `sudo pacman -R droidarm-git`.
More detail is in [packaging/arch/README.md](packaging/arch/README.md).

## Quick start

```bash
# 1. Get the code
git clone https://github.com/soumathings/droidarm.git
cd droidarm

# 2. Check your PC
bin/droidarm doctor

# 3. Build the Android image (one time, takes a few minutes, downloads about 150 MB)
bin/droidarm setup

# 4. Create an Android instance and wait for it to start
bin/droidarm create

# 5. Show its screen
bin/droidarm open android1
```

You will be asked for your password a few times. That is `sudo`: the containers need
administrator rights because Android uses special parts of the Linux kernel.

If you did not install the package, you can put `bin/droidarm` somewhere on your `PATH`, for example
`ln -s "$PWD/bin/droidarm" ~/.local/bin/droidarm`, so you can type just `droidarm`.

## Graphical interface (optional)

If you prefer buttons to commands:

```bash
bin/droidarm gui
```

You can see, create, open, start, stop and delete instances, check your PC and build the image,
all from one window. It needs two extra packages that the terminal tool does not:

| Distribution | Install |
|---|---|
| Arch, CachyOS, Manjaro | `sudo pacman -S python-gobject libadwaita polkit` |
| Debian, Ubuntu | `sudo apt install python3-gi gir1.2-adw-1 policykit-1` |
| Fedora | `sudo dnf install python3-gobject libadwaita polkit` |

The first time, press **Unlock**. Your desktop shows its own password dialog. droidarm never sees
or stores your password: the desktop handles it and starts a small helper that does the
administrator work.

Click **Open** on a running instance (or click its row) to see the Android screen in its own
window. A new instance opens its screen as soon as it has finished starting. Both the droidarm
window and the Android screens use the droidarm icon in your taskbar.

To add droidarm and its icon to your application menu, run
`python3 bin/droidarm-gui --install-launcher`. The Arch package does this for you.

### Skip the password prompt (optional)

If you would rather not use the dialog every time, you can turn it off. The easy way is the
button in the window's title bar. It shows an orange warning sign while the mode is off and a green
tick once it is on. Clicking it explains the risk and asks you to confirm. From a terminal:

```bash
droidarm install-permission     # shows exactly what it will add, then asks you to confirm
droidarm remove-permission      # undoes it
```

This adds one small file, `/etc/polkit-1/rules.d/50-droidarm.rules`. It names your user and one
exact command, so nothing else is opened up.

**Be aware of the trade-off.** The helper can create privileged containers, which is as powerful
as being root. With this file in place, anything that takes over your user account can use it
without a password. Only turn it on for a PC you trust.

It only works when droidarm is installed where only root can edit it, such as the Arch package.
A copy in your home folder is refused, because anything able to edit that copy would also get
root. It is off by default, and the Arch package does not turn it on for you.

## Everyday commands

| Command | What it does |
|---|---|
| `droidarm doctor` | Checks that your PC is ready |
| `droidarm setup` | Builds the Android image (run once, again after updating droidarm) |
| `droidarm create [name]` | Makes and starts a new instance |
| `droidarm list` | Shows your instances and their state |
| `droidarm open <name>` | Opens the Android screen in a window |
| `droidarm stop <name>` | Stops an instance (apps and data are kept) |
| `droidarm start <name>` | Starts a stopped instance |
| `droidarm adb <name> <adb command>` | Runs an adb command for that instance, for example `droidarm adb android1 install app.apk` |
| `droidarm remove <name>` | Deletes an instance and its data (it asks first) |

Useful options for `create`: `--width`, `--height`, `--dpi` (a lower dpi makes the interface
smaller), `--gpu auto|host|sw` and `--port`. See `droidarm create --help`.

### Several instances

Run `droidarm create` again, or `droidarm create work`. Each instance gets its own adb port
(5555, 5556, ...) and its own data folder under `~/.local/share/droidarm/instances/`. Open each
one in its own window with `droidarm open <name>`.

### Installing apps

Sign in to Google in the Play Store like on a phone and install apps normally. You can also
install an APK file with `droidarm adb <name> install file.apk`.

If Google says the device is "not certified", register it at
<https://www.google.com/android/uncertified>. You will need the device's Google Services
Framework ID, which free "Device ID" apps from the Play Store can show you.

## Good to know

* Tested on Arch based Linux with an AMD processor and AMD GPU. Other setups may need
  tweaks. Reports and fixes are welcome.
* 32-bit only ARM apps do not run (the translator in the image is 64-bit only).
* Sound is off in the scrcpy window for now.
* droidarm does not hide the device from Google's Play Integrity checks, and it is not meant to.
  Apps that require those checks may refuse to run.
* Please follow the terms of service of the apps and stores you use.

## How it works

The short version: Android runs inside a container on your PC and uses your real processor.
Code built for ARM is translated on the fly by a translator that ships inside the Android
image. A small helper library from this repository (`shim/`) also tells Android and the apps
that the device is ARM only, which makes app stores and apps pick the right builds.

The longer, still beginner friendly explanation is in [docs/HOW-IT-WORKS.md](docs/HOW-IT-WORKS.md).

## Contributing

Everyone is welcome, including people who are new to open source. Start with
[CONTRIBUTING.md](CONTRIBUTING.md). Good first jobs: testing on your distribution and GPU,
improving these docs, and polishing the graphical interface.

## Credits

* [redroid](https://github.com/remote-android/redroid-doc) provides the Android container image.
* [MindTheGapps](https://github.com/s1204IT/MindTheGappsBuilder) builds provide the Google apps
  package, downloaded at setup time and checked against a pinned hash.
* The ARM translator inside the image (`libndk_translation`) is Google's.
* `shim/third_party/jni.h` comes from the Android Open Source Project (Apache License 2.0).
* BlueStacks was studied, by observing its behaviour on the author's own installation, to
  understand how its ARM mode presents the device to apps. No BlueStacks code or files are
  used or included here, and the shim is original code.

Android is a trademark of Google LLC. BlueStacks is a trademark of its respective owner.
This project is not affiliated with or endorsed by either of them.

## AI disclosure

This project was developed with the help of an AI coding assistant (Claude, by Anthropic). The
assistant wrote and tested much of the code and documentation under the direction of the
maintainer, who reviews and is responsible for everything published here. Commits are made
under the maintainer's name only. See [AGENTS.md](AGENTS.md) for the rules the assistant follows.

## License

MIT. See [LICENSE](LICENSE).
