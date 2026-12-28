#!/bin/sh
# usage: .github/notes.sh release|nightly VERSION [TAG]   (from the tree's root)
# A release's notes on stdout: for a release, what's new from TAG's message (an annotated tag's, else its commit's);
# for a nightly, the commit it was built from and a link to the latest release (GH_REPO: owner/name). Then the install
# steps, each package named with VERSION.
rc=
kind=${1:?usage: notes.sh release|nightly VERSION [TAG]} version=${2:?usage: notes.sh release|nightly VERSION [TAG]}
if [ "$kind" = nightly ]; then
    cat <<EOF
**Nightly build: untested, for trying what's new.** Built from \`main\` at $(git rev-parse --short=7 HEAD) on $(date -u +%F). It can have
bugs the releases don't; for playing, take the [latest release](https://github.com/${GH_REPO:?set GH_REPO}/releases/latest).
EOF
else
    cat <<EOF
**Capcom vs. SNK Pro $version for Windows, Linux and the MiSTer**, built from the decompiled source.

New in $version:

EOF
    git tag -l --format='%(contents)' "${3:-$version}" | sed '/^-----BEGIN [A-Z]* SIGNATURE-----$/,$d'
    case $version in *-rc*) rc=1 ;; esac
    [ -n "$rc" ] && cat <<EOF

**This is a release candidate, for trying before $(echo "$version" | sed 's/-rc.*//') is out.** The games' own updaters don't offer it, so install it by hand, as below.
EOF
fi
mister="updating, run \`cvspro_update\` from the Scripts menu: it downloads the latest release, checks its signature and installs it. Your settings, saves, ROMs and disc are kept. A new install: install"
[ -n "$rc" ] && mister="to update, copy \`cvspro-mister-$version.tar.gz\` and \`cvspro_setup.sh\` into \`/media/fat/Scripts\` and run \`cvspro_setup\` from the Scripts menu. Your settings, saves, ROMs and disc are kept. A new install: install"
cat <<EOF

## Install

- **Windows:** unzip \`cvspro-windows-$version.zip\` anywhere and run \`cvspro.exe\`. Put MAME's \`gdl-0004.chd\` and \`cvsgd.zip\` in \`roms/cvs\` beside it, and/or your Japanese Dreamcast disc (a CHD, GDI, CUE/BIN or ISO image, or its files) in \`disc\`. \`PLAYING.md\` has the keys and settings. Upgrading: copy your \`roms\` and \`disc\` folders, \`cvspro.cfg\` and saves (the \`.bin\` files beside \`cvspro.exe\`) into the new folder.
- **Linux** (32-bit x86, for a Steam Machine or Steam Deck, or any x86-64 system with Steam's 32-bit libraries): unpack \`cvspro-linux-$version.tar.gz\` in your home folder and run \`CvSPro-i686.AppImage\`. Put MAME's \`gdl-0004.chd\` and \`cvsgd.zip\` in \`roms/cvs\` beside it, and/or your Japanese Dreamcast disc in \`disc\`. On a Steam Machine, do this in Desktop Mode, then in Steam choose "Add a Non-Steam Game", Browse, and pick the \`.AppImage\` to play it in Game Mode. \`PLAYING.md\` has the rest.
- **MiSTer:** $mister the Pinedra GPU core first (release 20261123 or later). Then copy \`cvspro-mister-$version.tar.gz\` and \`cvspro_setup.sh\` into \`/media/fat/Scripts\` and run \`cvspro_setup\` from the Scripts menu, which also adds \`cvspro_update\` for later updates. Put MAME's \`gdl-0004.chd\` and \`cvsgd.zip\` in \`/media/fat/games/cvspro/roms/cvs/\`, and/or your Japanese Dreamcast disc in \`/media/fat/games/cvspro/disc/\`, and start "Capcom vs. SNK (Pinedra)" under _Other. **Change game** in the OSD switches between the versions you have.

Each package has a \`.sha256\` beside it, and a \`.sig\` that the games' own updates check. Built again from the tag, the Linux and MiSTer games come out the same, byte for byte.

The original Capcom vs. SNK plays from MAME's \`capsnk.zip\` (beside Pro's files, in \`roms/cvs\`) and from its Japanese, USA and European discs (in \`disc\`).

**No game data included.**
EOF
