#!/bin/sh
# Builds MiSTer_CVSPRO: Main_MiSTer at a pinned commit, patched, plus the
# wrapper loop, cross-compiled in upstream's own toolchain container.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
out=${MISTER_BUILD:-$here/../../build/mister}
url=https://github.com/MiSTer-devel/Main_MiSTer.git
commit=3380931329b8acb442bd3d35a24d89f88641b7cf
img=cvspro-mister-hps

mkdir -p "$out"
out=$(cd "$out" && pwd)
src=$out/hps
host() { (cd "$1" && { pwd -W 2>/dev/null || pwd; }); }

if [ ! -d "$src/.git" ]; then
	git clone -q --filter=blob:none --no-checkout "$url" "$src"
fi
git -C "$src" checkout -q -f "$commit"
git -C "$src" clean -q -fdx -e bin
git -C "$src" apply "$here/agpl/wrapper/main-spd-quirk.patch" "$here/agpl/wrapper/main-mister.patch" "$here/agpl/wrapper/main-vrr.patch"
cp "$here/agpl/wrapper/cvspro_wrapper.cpp" "$here/agpl/wrapper/cvspro_joy_shm.h" "$here/agpl/wrapper/Makefile.cvspro" "$src/"
# the version string: the pinned commit's date, not the day's (git in the container refuses a tree another user owns,
# as on GitHub, and Makefile.cvspro then takes the day's)
vdate=$(git -C "$src" log -1 --format=%cd --date=format:%y%m%d "$commit")

if ! docker image inspect "$img" > /dev/null 2>&1; then
	docker build -q -t "$img" "$(host "$src/.devcontainer")"
fi
MSYS_NO_PATHCONV=1 docker run --rm -e VDATE="$vdate" -v "$(host "$src"):/src" -w /src "$img" \
	bash -c 'export PATH=$PATH:$(echo /usr/local/bin/gcc-arm-*/bin); make -f Makefile.cvspro VDATE=$VDATE' > "$out/hps.log" 2>&1 || {
	grep -E "error|Error" "$out/hps.log" | head -20
	exit 1
}
cp "$src/bin/MiSTer_CVSPRO" "$out/MiSTer_CVSPRO"
ls -l "$out/MiSTer_CVSPRO"
