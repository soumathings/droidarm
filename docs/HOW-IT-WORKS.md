# How droidarm works

This page explains the idea in plain language. You do not need to read it to use droidarm.

## 1. Android in a container

A container is a lightly isolated box on your Linux PC. droidarm starts Android 13 inside one
(using the [redroid](https://github.com/remote-android/redroid-doc) project). Android shares
your real kernel and processor, so it is fast, not a slow imitation of a whole computer.
That is also why the container needs administrator rights and a kernel with Android's
`binder` feature.

Each instance is one container with its own data folder, so instances do not affect each other.

## 2. Running ARM apps on an Intel or AMD processor

Many phone apps contain code for ARM processors, which your PC cannot run directly. The Android
image includes a translator (Google's `libndk_translation`) that converts ARM code to x86_64
while the app runs. Android loads it through a "native bridge", a plug-in slot for exactly
this job.

## 3. Why apps still did not behave like on a phone

Out of the box, two things give the game away:

* Java programs can ask "what processor am I on?" (`os.arch`). On a plain PC container the
  answer is `x86_64`.
* Apps and app stores read the list of supported processor types (`Build.SUPPORTED_ABIS` and
  friends). If x86_64 is in that list, the store may hand out the x86_64 version of an app, or
  the app may treat the device as an emulator.

## 4. What the helper library (`shim/`) changes

`shim/nbshim.c` is a very small native bridge. Android loads it instead of the translator, and
it passes all the real work straight on to the translator. The only difference is that, each
time Android starts an ARM app process, it also:

1. sets `os.arch` to `aarch64` for that process, and
2. rewrites the `Build` fields so that only ARM types are listed (the Android system itself
   still sees x86_64 and keeps working).

The Play Store and Play Services are themselves started as ARM processes (the image uses their
ARM builds), so the store sees an ARM device and serves ARM builds of apps. Those apps then
run as ARM processes and get the same ARM view.

This is the same idea the ARM mode of some Windows emulators uses. droidarm's version was
written from scratch after observing how such an emulator presents itself to apps.

## 5. Graphics

If you have an AMD, Intel or open source NVIDIA (`nouveau`) GPU, droidarm gives the container
access to the GPU's render device, and Android's graphics run on the GPU through the open
source Mesa drivers. Otherwise Android draws everything on the CPU, which works but is slower.

## 6. The pieces in this repository

| Path | What it is |
|---|---|
| `bin/droidarm` | The command line tool (Python, no extra packages) |
| `bin/droidarm-gui` | The optional window (GTK4 and libadwaita), see section 8 |
| `shim/nbshim.c` | The native bridge described above |
| `shim/build.sh` | Builds it with your own gcc |
| `shim/third_party/jni.h` | Android's Java Native Interface header (Apache License 2.0) |

`droidarm setup` builds the shim, downloads the Google apps package (checked against a pinned
hash), and builds one image from the redroid base, the Google apps and the shim. `droidarm
create` starts a container from that image with the right settings.

## 7. What it does not do

* It does not run 32-bit only ARM apps (the translator is 64-bit only).
* It does not fake Google's hardware attestation (Play Integrity). Apps that demand it can still
  refuse to run.
* It does not copy anything from other emulators.

## 8. The graphical interface and your password

Containers need administrator rights, but a window should not collect your password. So:

1. When you press **Unlock**, `droidarm-gui` starts `droidarm _helper` through `pkexec`. Your
   desktop shows its normal password dialog and handles the password itself.
2. The helper runs as an administrator and waits for short requests from the window over a
   private pipe, such as `list` or `stop android1`. Only a fixed list of droidarm commands is
   accepted, and nothing is run through a shell.
3. The window turns the answers into the list you see. Opening a screen (scrcpy) runs as you, not
   as an administrator.

The helper stops when you close the window.

### The optional password free rule

`droidarm install-permission` writes one polkit rule. The window starts the helper with exactly
`pkexec /path/to/droidarm _helper`, and the rule answers "yes" only when all of these are true:
the action is `pkexec`, the command line is that exact text, the user is the one named in the
file, and that user is sitting at the PC (a local, active session). The rule is refused for any
copy of droidarm that a normal user can edit, because editing the copy would then be a way to
become root. `droidarm remove-permission` deletes the file, but only if droidarm made it. The window's title bar
button runs these same two commands through the helper, and learns whether the rule is installed from
the `permission` field of `droidarm status --json` (only the helper can see that folder).
