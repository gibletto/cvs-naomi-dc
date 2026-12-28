#!/bin/sh
# usage: tools/linux/package.sh VERSION BUILD OUTDIR   (in Dockerfile's toolchain)
# The Linux package: OUTDIR/cvspro-linux-VERSION.tar.gz, as the Windows zip with CvSPro-i686.AppImage in place of
# the executables (cvspro, libSDL3.so.0 and libxkbcommon.so.0 in it, with cvspro.desktop and the icon; cvspro-relay beside it,
# relay.sh's static 64-bit one from BUILD/relay), and its .sha256. The game keeps its
# data, cvspro.cfg and saves beside the AppImage ($APPIMAGE, port/sdl/start.c).
set -eu
v=${1:?usage: package.sh VERSION BUILD OUTDIR} build=${2:?} out=${3:?}
port=$(cd "$(dirname "$0")/../.." && pwd)
name=cvspro-linux-$v
stage=$(mktemp -d)
s=$stage/$name
cmake --install "$build" --prefix "$s" > /dev/null
app=$stage/AppDir
mkdir "$app"
mv "$s/cvspro" "$s/libSDL3.so.0" "$app/"
rm "$s/cvsprodc"
tar -xzOf "$build/relay/cvspro-relay-linux-x86_64-$v.tar.gz" "cvspro-relay-linux-x86_64-$v/cvspro-relay" > "$s/cvspro-relay"
chmod 755 "$s/cvspro-relay"
# SDL's Wayland needs libxkbcommon, which SteamOS lacks in 32 bits; SDL loads it from its own folder first
cp -L /usr/lib/i386-linux-gnu/libxkbcommon.so.0 "$app/libxkbcommon.so.0"
ln -s cvspro "$app/AppRun"
cp "$port/tools/linux/cvspro.desktop" "$app/cvspro.desktop"
# the icon, 256 by 256, made from port/data/art
python3 -I "$port/port/tools/art.py" png256 "$app/cvspro.png"
ln -s cvspro.png "$app/.DirIcon"
chmod 644 "$app/cvspro.png"
chmod 644 "$app/cvspro.desktop" "$app/libSDL3.so.0" "$app/libxkbcommon.so.0"
# its files and its own time the commit's (mksquashfs refuses those options with SOURCE_DATE_EPOCH set)
t=${SOURCE_DATE_EPOCH:-0}
env -u SOURCE_DATE_EPOCH mksquashfs "$app" "$stage/app.squashfs" -root-owned -noappend -comp zstd -all-time "$t" -mkfs-time "$t" \
    -quiet > /dev/null
# no version in its name: an update writes over it in place, so shortcuts to it keep working
cat /opt/runtime-i686 "$stage/app.squashfs" > "$s/CvSPro-i686.AppImage"
chmod 755 "$s/CvSPro-i686.AppImage"
mkdir -p "$s/roms/cvs" "$s/disc"
touch "$s/roms/cvs/PUT gdl-0004.chd AND cvsgd.zip OR capsnk.zip HERE.txt" "$s/disc/PUT THE DISCS HERE (AN IMAGE OR ITS FILES).txt"
lic=$port/LICENSE; [ -f "$lic" ] || lic=${CVSPRO_DECOMP:-$port/..}/LICENSE    # the public tree has it at its root
cp "$lic" "$s/LICENSE.txt"
cp "$port/NOTICE.md" "$s/NOTICE.md"
chmod 644 "$s"/*.md "$s/LICENSE.txt" "$s"/*/*/*.txt "$s"/disc/*.txt
# every file with the commit's time (SOURCE_DATE_EPOCH), so one commit makes the same package
tar --sort=name --owner=0 --group=0 --numeric-owner --mtime="@${SOURCE_DATE_EPOCH:-0}" \
    -C "$stage" -cf "$stage/$name.tar" "$name"
gzip -9n < "$stage/$name.tar" > "$out/$name.tar.gz"
(cd "$out" && sha256sum "$name.tar.gz" > "$name.tar.gz.sha256")
rm -rf "$stage"
ls -l "$out/$name.tar.gz"
