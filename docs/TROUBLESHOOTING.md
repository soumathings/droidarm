# Troubleshooting

Start with `bin/droidarm doctor`. It checks the common problems and prints a fix for each.

## "kernel has Android 'binder' support" fails

Android needs a Linux kernel feature called binder. Many kernels have it, some do not.

1. Check: `grep binder /proc/filesystems`. If you see a line with `binder`, you are fine.
2. If not, try a kernel that includes it. On Arch based systems `linux-zen` and `linux-cachyos`
   do. On other systems look for a "zen", "xanmod" or "liquorix" kernel, or the
   `binder_linux` module (`sudo modprobe binder_linux`).
3. Reboot into the new kernel and run `bin/droidarm doctor` again.

## The window says "pkexec was not found", or no password dialog appears

The window asks your desktop for administrator rights through polkit. Install it
(for example `sudo pacman -S polkit`) and make sure your desktop runs a polkit authentication
agent (KDE, GNOME and most others do). You can always use droidarm in a terminal instead.

## The window does not start and mentions PyGObject or libadwaita

Install the extra packages listed in the "Graphical interface" part of the README.

## The Android screen shows but graphics are slow

Check which graphics mode the instance uses: `droidarm create` prints it when the instance is
made ("Using the GPU" or "Using the CPU"). The CPU mode works everywhere but is slower.

## "No supported GPU found" or I have an NVIDIA card

GPU mode uses the open source Mesa drivers. It works with AMD (`amdgpu`), Intel (`i915`, `xe`)
and the open source NVIDIA driver (`nouveau`). It does not work with NVIDIA's proprietary
driver, so droidarm falls back to the CPU.

If your laptop has both an integrated GPU (AMD or Intel) and an NVIDIA card, droidarm picks
the integrated one automatically. You can see the render devices with `ls /dev/dri` and the
driver of each with `ls -l /sys/class/drm/renderD*/device/driver`.

## "The Android image has not been built yet"

Run `bin/droidarm setup` first. It builds the image once.

## Setup stops with a checksum error

The Google apps package did not match the expected hash, so it was deleted and nothing was
installed. Try again later. If it keeps happening, open an issue with the full message.

## The Play Store says the device is not certified

Register the device at <https://www.google.com/android/uncertified>. You need the device's
Google Services Framework ID, which free "Device ID" apps can show. Sign-in usually works a few
minutes after registering.

## An app only works in some situations, or the Play Store serves the wrong version

Play Services can update itself to a build that is not ARM. To go back to the built in ARM
version, run (replace `android1` with your instance name):

```bash
droidarm adb android1 shell pm uninstall com.google.android.gms
```

Then restart the instance with `droidarm stop android1` and `droidarm start android1`.

## Android suddenly restarts and the log mentions "pthread_create failed"

Containers have a limit on how many threads they may use, and Android can hit it. droidarm
turns that limit off (`--pids-limit=0`). If you create containers yourself, add that option.

## No sound

Sound is turned off in the scrcpy window for now, because scrcpy's default audio format is
missing from this Android image.

## "StopSignal SIGTERM failed" when stopping

Harmless. Android ignores the polite stop request, so podman stops it the hard way, which is
fine because app data is stored safely on disk.

## I want to start over

`droidarm remove <name>` deletes an instance and its data (it asks first). Then
`droidarm create` makes a fresh one. To rebuild the image from scratch run `droidarm setup`
again.

## Still stuck?

Open an issue and include: the output of `bin/droidarm doctor`, your distribution, your
CPU and GPU, and what you ran.
