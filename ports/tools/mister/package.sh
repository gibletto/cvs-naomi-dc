#!/bin/sh
# usage: tools/mister/package.sh VERSION OUTDIR   (Git Bash)
# The MiSTer package: OUTDIR/cvspro-mister-VERSION.tar.gz (files below /media/fat, with games/cvspro/MANIFEST) and
# cvspro_setup.sh beside it, which installs it. PND_EXE: the game (build-pnd/cvspro-pinedra); WRAPPER: MiSTer_CVSPRO
# (build-hps.sh's, in build/mister).
set -e
v=${1:?usage: package.sh VERSION OUTDIR} out=${2:?usage: package.sh VERSION OUTDIR}
port=$(cd "$(dirname "$0")/../.." && pwd)
exe=${PND_EXE:-$port/build-pnd/cvspro-pinedra} wrapper=${WRAPPER:-$port/build/mister/MiSTer_CVSPRO}
name=cvspro-mister-$v
s=$out/$name
rm -rf "$s" && mkdir -p "$s/games/cvspro/bin" "$s/games/cvspro/licenses/MiSTer_CVSPRO/source" "$s/_Other" "$s/Scripts"
cp "$wrapper" "$s/MiSTer_CVSPRO"
cp "$exe" "$s/games/cvspro/bin/cvspro-pinedra"
cp "$port/port/mister/cvspro-pinedra.sh" "$s/games/cvspro/cvspro-pinedra"
cp "$port/MISTER.md" "$s/games/cvspro/README.md"
lic=$port/LICENSE; [ -f "$lic" ] || lic=$port/../LICENSE    # the public tree has it at its root
cp "$lic" "$s/games/cvspro/licenses/LICENSE.txt"
cp "$port/NOTICE.md" "$s/games/cvspro/licenses/NOTICE.md"
cp "$port/port/ext/gekkonet/LICENSE" "$s/games/cvspro/licenses/GekkoNet.txt"         # netplay's libraries
cp "$port/port/ext/gekkonet/thirdparty/zpp/LICENSE" "$s/games/cvspro/licenses/zpp_bits.txt"
cp "$port/port/ext/monocypher/LICENCE.md" "$s/games/cvspro/licenses/Monocypher.txt"
cp "$port/port/ext/mame/LICENSE" "$s/games/cvspro/licenses/MAME-315-5881.txt"               # the cartridge's security chip
cp "$port/tools/mister/agpl/LICENSE" "$port/tools/mister/agpl/NOTICE.md" "$s/games/cvspro/licenses/MiSTer_CVSPRO/"
cp "$port/tools/mister/agpl/wrapper/"* "$port/tools/mister/build-hps.sh" "$s/games/cvspro/licenses/MiSTer_CVSPRO/source/"
cp "$port/tools/mister/cvspro_setup.sh" "$port/tools/mister/cvspro_update.sh" "$s/Scripts/"
# one menu entry, which opens the version played last (the OSD's Change game picks another), and a shortcut for each
# version, to copy into _Other by hand. One setname for all (one MiSTer.ini section, one button map); the wrapper takes
# a shortcut's version from the file's path
mkdir -p "$s/games/cvspro/shortcuts"
{ echo "Capcom vs. SNK:last"; echo "CVSPRO Arcade:arcade"; echo "CVSPRO Dreamcast:dc"; echo "CVS Arcade:cvs-arcade"; echo "CVS Dreamcast Japan:cvs-japan"
    echo "CVS Dreamcast USA:cvs-usa"; echo "CVS Dreamcast Europe:cvs-europe"; } | while IFS= read -r m; do
    case $m in *:last) to=_Other ;; *) to=games/cvspro/shortcuts ;; esac
    printf '%s\n' '<mistergamedescription>' '  <rbf>pinedra/config/Pinedra Collection</rbf>' \
        '  <setname same_dir="1">CVSPRO Pinedra</setname>' "  <file delay=\"0\" type=\"f\" index=\"0\" path=\"${m#*:}\"/>" \
        '</mistergamedescription>' > "$s/$to/${m%%:*} (Pinedra).mgl"
done
echo "$v" > "$s/games/cvspro/VERSION"
(cd "$s" && find . -type f ! -path ./games/cvspro/MANIFEST | sed 's|^\./||' | LC_ALL=C sort |
    while IFS= read -r f; do sha256sum "$f"; done | sed 's/ \*/  /' > games/cvspro/MANIFEST)
# every file with the commit's time (SOURCE_DATE_EPOCH), so one commit makes the same package
tar --sort=name --owner=0 --group=0 --numeric-owner --mode='u+rwX,go+rX,go-w' --mtime="@${SOURCE_DATE_EPOCH:-0}" \
    -C "$s" -cf "$out/$name.tar" .
gzip -9nf "$out/$name.tar"
cp "$port/tools/mister/cvspro_setup.sh" "$out/cvspro_setup.sh"
(cd "$out" && sha256sum "$name.tar.gz" cvspro_setup.sh > "$name.sha256")
rm -rf "$s"
ls -l "$out/$name.tar.gz" "$out/cvspro_setup.sh"
