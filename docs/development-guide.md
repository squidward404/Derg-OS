# Derg OS Development and Collaboration Guide

**Purpose:** Explain how the current project is organized, where OS settings belong, how to test changes, and what collaborators should push to GitHub.

This guide describes the repository and development setup as they exist today. It distinguishes confirmed configuration from planned work; it does not imply that a bootable ISO already exists.

## Contents

- **1.** [The short version](#1-the-short-version)
- **2.** [Where things are](#2-where-things-are)
- **3.** [Repository map](#3-repository-map)
- **4.** [Where to change OS properties](#4-where-to-change-os-properties)
- **5.** [Safe preview workflow](#5-safe-preview-workflow)
- **6.** [Build workflow and current limitations](#6-build-workflow-and-what-is-not-ready-yet)
- **7.** [Adding a feature reproducibly](#7-how-to-add-a-feature-reproducibly)
- **8.** [GitHub collaboration](#8-github-collaboration-what-to-push)
- **9.** [Current project status](#9-current-project-status)
- **10.** [Useful terms](#10-useful-terms)
- **11.** [One rule to remember](#11-one-rule-to-remember)

## 1. The short version

Think of Derg OS as five layers:

1. **Zorin host** — the existing computer's operating system. It runs Git, the editor, Xephyr, and the two Debian chroots.
2. **Git repository** — the shareable source of truth: artwork, configuration, scripts, applications, and documentation.
3. **Preview chroot** — a separate Debian installation used to run XFCE inside Xephyr and test the appearance.
4. **Build chroot** — a separate Debian installation with Debian Live Build tools. It turns repository configuration into an ISO.
5. **ISO** — the eventual installable/live operating-system image produced by the build. It has not yet been built and tested.

The preview and build chroots are **not** the repository. Installing a package or changing a file only inside a chroot is a local experiment unless that change is also represented in Git-controlled configuration.

## 2. Where things are

The repository on the development host is:

```text
/home/atomic/Documents/my-projects/Derg-OS
```

The same repository is bind-mounted into the build chroot at:

```text
/work/Derg-OS
```

The current chroots are separate:

| Environment | Host path | Use |
|---|---|---|
| Debian build chroot | `/srv/derg-build/trixie` | Run Live Build and produce a future ISO |
| Debian preview chroot | `/srv/derg-preview/trixie` | Run XFCE and test desktop changes |
| Nested X display | `:2` | Show the preview XFCE session in a Xephyr window on Zorin |

Use the repository path for edits. The build chroot sees those same edits through `/work/Derg-OS`; the preview chroot does not automatically see them unless a file is copied or installed there.

### Host, preview, and build are different contexts

- **On Zorin (host):** use Git, edit repository files, start Xephyr, and enter a chroot.
- **Inside the preview chroot:** install temporary test packages, inspect XFCE, and verify visual behavior.
- **Inside the build chroot:** configure and run Debian Live Build. This is not the place to make unrecorded final desktop changes.
- **In the repository:** save the configuration that should be recreated by every build and shared with collaborators.

An `apt install` in the preview chroot changes only the preview. It does not install that package into the final OS. An `apt install` in the build chroot often installs build tools, not packages in the final OS. Final-image packages belong in a Live Build package list.

## 3. Repository map

| Path | Purpose | Current state |
|---|---|---|
| `README.md` | Project summary and goals | Present |
| `artwork/logo/` | Original logo artwork | `derg.svg` is present |
| `artwork/wallpaper/` | Original wallpaper artwork | `derg-OS.png` is present |
| `applications/ethiopian-calendar/` | Calendar application source | Reserved; not completed |
| `applications/ethiopian-clock/` | Clock application source | Reserved; not completed |
| `config/includes.chroot/` | Files copied into the future image at matching filesystem paths | Wallpaper, XFCE defaults, and wallpaper kiosk policy are configured |
| `config/hooks/live/` | Executable scripts run during Live Build | Removes stock XFCE background assets and secures the Derg wallpaper/config |
| `config/package-lists/` | Lists of packages to install in the final image | No package list is present yet |
| `desktop/xfce/` | Planned XFCE customization source files | No files are present yet |
| `localization/` | Planned localization source files | No files are present yet |
| `build/` | Build-related project files | No build automation is present yet |
| `docs/` | Project documentation | This guide is being added here |

The `artwork/` copy is the editable source image. `config/includes.chroot/usr/share/backgrounds/derg-os/derg-OS.png` is the copy installed into the target OS. Linux paths are case-sensitive; keep the spelling `derg-OS.png` consistent.

<p style="page-break-before: always;">&nbsp;</p>

## 4. Where to change OS properties

The repository should contain the lasting definition of each change. Use this map:

| Desired change | Source-controlled location |
|---|---|
| Default wallpaper image | `artwork/wallpaper/derg-OS.png` |
| Install that image into the OS | `config/includes.chroot/usr/share/backgrounds/derg-os/derg-OS.png` |
| XFCE wallpaper defaults | `config/includes.chroot/usr/share/desktop-base/profiles/xdg-config/xfce4/xfconf/xfce-perchannel-xml/xfce4-desktop.xml` |
| Prevent normal users changing the backdrop in XFCE | `config/includes.chroot/etc/xdg/xfce4/kiosk/xfdesktop.kioskrc` |
| Lock wallpaper Xfconf properties for normal users | The `unlocked="root;@sudo"` rules in the system XFCE profile |
| Remove stock XFCE wallpaper assets | `config/hooks/live/0100-remove-xfce-wallpapers.hook.chroot` |
| Packages in the final OS | Add a file such as `config/package-lists/derg-os.list.chroot` |
| A system file in the final OS | Put it below `config/includes.chroot/` at its target path |
| A build-time operation | Add a narrowly scoped executable under `config/hooks/live/` |
| Ethiopian calendar/clock source | The corresponding directory below `applications/` |
| Locale, fonts, and localization policy | Add reproducible source under `localization/` and/or the appropriate package list, include, or hook |

### How the wallpaper default works

The wallpaper image must exist in the built system at:

```text
/usr/share/backgrounds/derg-os/derg-OS.png
```

XFCE reads its default backdrop properties from the desktop-base XFCE profile. The profile in `config/includes.chroot/` overrides Debian's stock defaults and includes the active Xephyr output name (`monitordefault`) as well as `monitor0` and `monitor1`.

The Live Build hook removes the stock image files in `/usr/share/backgrounds/xfce` (provided by `xfdesktop4-data`) while keeping the XFCE desktop package installed. The kiosk file sets `CustomizeBackdrop=NONE`, which disables wallpaper customization in the XFCE desktop settings UI. The system profile also locks the backdrop properties for ordinary users while allowing `root` and members of the `sudo` group to override them through system administration. The hook makes the wallpaper, profile, and kiosk files root-owned and not writable by ordinary users.

This follows Xfce's supported [Xfconf kiosk/locking configuration](https://docs.xfce.org/xfce/xfconf/start). Administrators can still change the policy by editing the system configuration as root and rebuilding/restarting the session. The XFCE settings GUI remains disabled until an administrator changes or removes the kiosk rule.

The monitor name matters: the preview's X server reported its output as `default`. Setting only `monitor0` did not change the visible desktop. When troubleshooting a different display, inspect the output name and the live XFCE channel **inside the same preview session**:

```sh
xrandr --listmonitors
xfconf-query -c xfce4-desktop -lv
```

The current preview has been visually confirmed with the Derg wallpaper. The source-controlled profile and installed image make this reproducible in a future image build; they do not retrofit an ISO that was already created.

If you edit the original artwork, update the installed copy too and compare them:

```sh
cmp artwork/wallpaper/derg-OS.png \
  config/includes.chroot/usr/share/backgrounds/derg-os/derg-OS.png
```

No output and exit status `0` means the copies match.

### Preview changes are not automatically permanent

Changing the wallpaper in XFCE or running `xfconf-query` updates the running preview user's settings. It is useful for experiments and diagnosis, but does not by itself change the repository or future ISO. Once a preview change is approved, put its default in the relevant file under `config/includes.chroot/` (or create a build hook/package list when appropriate), then test from that source.

Likewise, files edited under `/etc` inside either chroot are local to that chroot unless they are added to the repository configuration. Recreating a chroot or building on another collaborator's machine will not reproduce undocumented changes.

## 5. Safe preview workflow

The preview uses Xephyr to display Debian XFCE inside a window on Zorin. Do not confuse host display `:0` with the nested preview display `:2`.

### On Zorin (host)

Check whether Xephyr is already running before starting another instance:

```sh
ps -eo pid,user,args | grep '[X]ephyr'
```

If it is not running, the handoff's preview command is:

```sh
Xephyr :2 -screen 1280x800 -resizeable -nolisten tcp \
  -auth "$HOME/.Xauthority"
```

Allow only the local root account used by the chroot to connect to the nested display:

```sh
xhost +SI:localuser:root
```

Do not replace this with unrestricted `xhost +`.

### In the preview chroot

The required `/dev`, `/proc`, `/sys`, and `/run` mounts may already be active. Check mount state before repeating bind-mount commands. Then enter the preview:

```sh
findmnt -R /srv/derg-preview/trixie
sudo chroot /srv/derg-preview/trixie /bin/bash
```

Inside that shell, select the nested display and start XFCE:

```sh
export DISPLAY=:2
dbus-run-session -- startxfce4
```

Keep the terminal open while the preview session is running. Confirm the session/display before diagnosing desktop behavior:

```sh
echo "$DISPLAY"
pgrep -a xfce4-session
```

The expected display is `:2`. If a setting works in one session but not another, confirm you are inspecting the right chroot, user, display, monitor, and workspace.

## 6. Build workflow and what is not ready yet

The build chroot contains Debian Live Build tools and has the repository available at `/work/Derg-OS`. Enter it from the host with:

```sh
sudo chroot /srv/derg-build/trixie /bin/bash
```

Then work from the repository mount:

```sh
cd /work/Derg-OS
```

The build setup is **not yet complete**. There are currently no package-list files, and the full Live Build configuration, localization integration, application packaging, and ISO validation remain to be done. Do not treat the manually prepared preview chroot as the final OS image.

When the repository's Live Build configuration is ready, the high-level process is:

1. Review the package lists, includes, hooks, and build configuration in Git.
2. Run Live Build from `/work/Derg-OS` in the build chroot.
3. Inspect the build output and logs; resolve errors rather than ignoring them.
4. Boot the generated ISO in an isolated test environment.
5. Verify XFCE, Amharic text/fonts, wallpaper, applications, and shutdown/reboot behavior.
6. Only then call the ISO tested or ready to share.

Generated files such as `binary/`, `chroot/`, `cache/`, ISO images, and logs are build outputs, not source. The current `.gitignore` excludes these common outputs.

## 7. How to add a feature reproducibly

Use the same loop for wallpaper, localization, themes, packages, and applications:

1. **State the desired result.** Example: “New XFCE sessions use the Derg wallpaper.”
2. **Find the source file for that property.** Use the map in section 4.
3. **Experiment in the preview only if needed.** Record the exact working setting and the monitor/workspace it affects.
4. **Encode it in the repository.** Use an include for a file, a package list for packages, or a hook for an operation that must happen during build.
5. **Validate the source.** Parse XML, check script syntax/permissions, and verify referenced files exist.
6. **Test in the preview, then in a newly built image.** A preview test does not replace booting the final ISO.
7. **Commit the source and useful documentation.** Do not commit the chroot or generated ISO.

### Packages versus files versus hooks

- **Package list:** declares packages installed into the final image. It is the right place for XFCE, fonts, utilities, and application dependencies.
- **Include:** copies a repository file into the target filesystem. For example, a file at `config/includes.chroot/etc/example.conf` becomes `/etc/example.conf`.
- **Hook:** runs a script during image construction. Use it only when copying a file or declaring a package is not sufficient. Keep it small, executable, and explicit about failures.

These are different mechanisms. Installing a program into the preview chroot is not a substitute for adding it to a package list.

## 8. GitHub collaboration: what to push

GitHub should contain the files needed to understand, review, and reproduce Derg OS:

- application source;
- artwork used by the OS;
- Live Build package lists, includes, hooks, and configuration;
- documentation and tests;
- `.gitignore` and other project configuration.

Do **not** push:

- `/srv/derg-build/trixie` or `/srv/derg-preview/trixie`;
- bind mounts, installed package databases, or personal chroot state;
- `binary/`, `chroot/`, `cache/`, generated `.iso`/`.img` files, and build logs;
- passwords, tokens, private keys, or personal machine files.

The chroots live outside the repository and are each developer's local tools. Collaborators share reproducible instructions and configuration through Git, not copies of those full Debian installations.

A collaborator who clones the repository receives the source files, not a ready-made Debian desktop. Their chroot paths, installed test packages, running display, and local preview state are machine-specific; document setup steps, but do not add those local environments to the repository.

### A simple branch-and-pull-request routine

1. Start from the repository's agreed base branch and update it.
2. Create a small feature branch, such as `feature/amharic-locale`.
3. Make one related set of changes.
4. Review exactly what will be shared:

```sh
git status --short
git diff
```

5. Stage only the intended files, then inspect the staged patch:

```sh
git add <specific-files>
git diff --cached
```

6. Commit with a clear message and push the feature branch:

```sh
git commit -m "Configure Amharic locale defaults"
git push -u origin <branch-name>
```

7. Open a pull request so a collaborator can review the change before it is merged.

Do not use `git add .` until you understand every listed change. This working tree already contains local asset moves and other uncommitted edits; inspect `git status` and review each deletion/addition before staging. In particular, make sure the wallpaper/logo asset moves are intentional and included, rather than accidentally pushing only the deletions from `resources/`.

Never commit directly to a shared branch unless the collaborators have agreed to that workflow. Do not commit secrets. If a change is not ready, keep it on a feature branch or leave it unstaged.

## 9. Current project status

### Confirmed

- Debian 13 (Trixie) build and preview chroots exist separately.
- XFCE can be displayed in Xephyr on `:2`.
- The Derg wallpaper is visible in the current preview.
- The repository contains the original wallpaper and an installed-image copy.
- The repository contains a single Derg wallpaper default, an XFCE kiosk restriction, Xfconf property locks, and a hook that removes stock XFCE backdrop files.
- The repository contains starter application directories for the Ethiopian calendar and clock.

### Still to do

- Complete the Debian Live Build configuration and package lists.
- Make locale and font configuration reproducible from the repository; the previous locale setup was performed inside the build chroot.
- Finish XFCE theme, icon, panel, menu, and application defaults.
- Develop and package the Ethiopian calendar and clock.
- Resolve and test Xpra clipboard behavior (support being enabled is not the same as copy/paste working).
- Build the ISO, boot it, and verify the actual image.
- Build and test the wallpaper lock in a fresh image; the current preview's wallpaper was visually tested before the kiosk policy was added.

## 10. Useful terms

| Term | Meaning |
|---|---|
| **Host** | Zorin OS, the existing development computer's operating system |
| **Chroot** | A separate Debian filesystem entered from the host; it is not a VM and is not the Git source |
| **Preview** | The Debian chroot running XFCE for visual testing |
| **Build chroot** | The Debian chroot containing Live Build tools |
| **Xephyr** | A nested X server that displays the preview desktop in a host window |
| **Live Build** | Debian's tooling for assembling a live system and ISO from configuration |
| **Include** | A source file copied into the target image at a matching filesystem path |
| **Hook** | A script run during image construction |
| **Package list** | A version-controlled declaration of packages to install into the final image |
| **ISO** | The distributable image; it is generated output, not the source project |

## 11. One rule to remember

**If a change must appear in every collaborator's build, it must be represented in the Git repository.** The preview proves that a setting can work; the repository configuration makes it repeatable; the built and boot-tested ISO proves it made it into the OS.
