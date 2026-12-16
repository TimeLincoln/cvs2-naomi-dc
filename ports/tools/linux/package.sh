#!/bin/sh
# usage: tools/linux/package.sh VERSION BUILD OUTDIR   (in Dockerfile's toolchain)
# The Linux package: OUTDIR/cvs2-linux-VERSION.tar.gz, as the Windows zip with CvS2-i686.AppImage in place of
# the executables (cvs2, libSDL3.so.0 and libxkbcommon.so.0 in it, with cvs2.desktop and the icon; cvs2-relay beside it,
# relay.sh's static 64-bit one from BUILD/relay), and its .sha256. The game keeps its
# data, cvs2.cfg and saves beside the AppImage ($APPIMAGE, port/sdl/start.c).
set -eu
v=${1:?usage: package.sh VERSION BUILD OUTDIR} build=${2:?} out=${3:?}
port=$(cd "$(dirname "$0")/../.." && pwd)
name=cvs2-linux-$v
stage=$(mktemp -d)
s=$stage/$name
cmake --install "$build" --prefix "$s" > /dev/null
app=$stage/AppDir
mkdir "$app"
mv "$s/cvs2" "$s/libSDL3.so.0" "$app/"
rm "$s/cvs2dc"
tar -xzOf "$build/relay/cvs2-relay-linux-x86_64-$v.tar.gz" "cvs2-relay-linux-x86_64-$v/cvs2-relay" > "$s/cvs2-relay"
chmod 755 "$s/cvs2-relay"
# SDL's Wayland needs libxkbcommon, which SteamOS lacks in 32 bits; SDL loads it from its own folder first
cp -L /usr/lib/i386-linux-gnu/libxkbcommon.so.0 "$app/libxkbcommon.so.0"
ln -s cvs2 "$app/AppRun"
cp "$port/tools/linux/cvs2.desktop" "$app/cvs2.desktop"
# the icon, 256 by 256, made from port/data/art
python3 -I "$port/port/tools/art.py" png256 "$app/cvs2.png"
ln -s cvs2.png "$app/.DirIcon"
chmod 644 "$app/cvs2.png"
chmod 644 "$app/cvs2.desktop" "$app/libSDL3.so.0" "$app/libxkbcommon.so.0"
# its files and its own time the commit's (mksquashfs refuses those options with SOURCE_DATE_EPOCH set)
t=${SOURCE_DATE_EPOCH:-0}
env -u SOURCE_DATE_EPOCH mksquashfs "$app" "$stage/app.squashfs" -root-owned -noappend -comp zstd -all-time "$t" -mkfs-time "$t" \
    -quiet > /dev/null
# no version in its name: an update writes over it in place, so shortcuts to it keep working
cat /opt/runtime-i686 "$stage/app.squashfs" > "$s/CvS2-i686.AppImage"
chmod 755 "$s/CvS2-i686.AppImage"
mkdir -p "$s/roms/cvs2" "$s/disc"
touch "$s/roms/cvs2/PUT gdl-0007a.chd OR gdl-0008.chd AND cvs2gd.zip HERE.txt" "$s/disc/PUT THE JAPANESE DISC HERE (AN IMAGE OR ITS FILES).txt"
lic=$port/LICENSE; [ -f "$lic" ] || lic=${CVS2_DECOMP:-$port/..}/LICENSE    # the public tree has it at its root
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
