"""Take from your own copy of the game what the build does not make from source.

usage: cvsrom.py ROMDIR BUILDDIR
       cvsrom.py --encrypt ROMDIR IMAGE OUT
       cvsrom.py --io ROMDIR BUILDDIR

ROMDIR holds the disc and its PIC, from the MAME set cvsgd: gdl-0004.chd (or SNKGD_SL.BIN as the
GD-ROM has it) and cvsgd.zip (or 317-5076-jpn.pic). The game image, SNKGD_SL.BIN, is DES-encrypted
with the PIC's key (an SNKGD_SL.BIN decrypted already needs no PIC). Written to BUILDDIR:

  link/data_2D0000.bin  the rest of the game's data (0x2D0000 to the end): the pictures, the sound
                        and the stages
  orig/nla6149.h        the program Sega's library sends to the I/O controller's own processor

With --encrypt, IMAGE (the build's decrypted SNKGD_SL.BIN) is encrypted again with the PIC's key and
written to OUT, which is then the GD-ROM's file, and checked against it.

With --io, only orig/nla6149.h is written, which is all the original Capcom vs. SNK's arcade program needs: from
capsnk.zip (MAME's set of its cartridge) if ROMDIR has it, else from Pro's disc.
"""
import hashlib
import struct
import sys
import zipfile
from pathlib import Path

from Crypto.Cipher import DES

sys.path.insert(0, str(Path(__file__).resolve().parent))
import chd  # noqa: E402

CHD = "gdl-0004.chd"
GAME = "SNKGD_SL.BIN"
PIC = "317-5076-jpn.pic"
PICS = ("cvsgd.zip", "naomigd.zip", PIC)  # the PIC, or a zip of the set that holds it
SHA1 = "7462c2166d329c655b4b6ec312c069e886056349"  # the decrypted image
DISC_SHA1 = "d07271d964bf6421ea9f13e10ecec57c6e995b2e"  # the image as the GD-ROM has it
HIGH = 45000  # the high-density area's first LBA: track 3, with the file system
DATA = 0x2D0000  # the game's data after the fighters', to the image's end (the build makes the rest)
IO6149 = (0x1A6548, 0x1FF0)  # the I/O controller's program in the image (main's D)
CARTRIDGE, EPROM = "capsnk.zip", "epr-23511c.ic22"  # the original's, and its ROM of programs
EPROM_SHA1 = "1f7b89ba99e018cc85022fa852d56d4e345e1bd2"
EPROM_IO6149 = (0x1A60B0, 0x1FF0)


def iso_files(disc, track):
    """the volume's name and {name: (lba, size)} of the files in the file system's root"""
    sector = lambda lba, n=1: disc.user_data(track + lba - HIGH, n)
    pvd = sector(HIGH + 16)
    assert pvd[1:6] == b"CD001", "no ISO9660 volume"
    lba, size = struct.unpack_from("<I", pvd, 158)[0], struct.unpack_from("<I", pvd, 166)[0]
    data, out, o = sector(lba, -(-size // 2048)), {}, 0
    while o < len(data):
        if not data[o]:  # records don't cross a sector
            o = (o // 2048 + 1) * 2048
            continue
        rec = data[o:o + data[o]]
        name = rec[33:33 + rec[32]]
        if name not in (b"\0", b"\1") and not rec[25] & 2:
            out[name.decode().split(";")[0]] = struct.unpack_from("<I", rec, 2)[0], struct.unpack_from("<I", rec, 10)[0]
        o += len(rec)
    return pvd[40:72].decode().strip(), out


def disc_files(path):
    """the volume's name and {name: bytes} of every file of the CHD's data track"""
    disc = chd.CHD(path)
    track = next(first for num, kind, first, n in disc.tracks() if num == 3)
    volume, files = iso_files(disc, track)
    return volume, {name: disc.user_data(track + lba - HIGH, -(-size // 2048))[:size]
                    for name, (lba, size) in files.items()}


def des(pic):
    """DES with the PIC's key"""
    return DES.new((bytes(pic[0x780 + 2 * i] for i in range(7)) + bytes([pic[0x7A0]]))[::-1], DES.MODE_ECB)


def decrypt(pic, data):
    """ECB, each 8-byte block byte-reversed before and after (reversing the whole buffer reverses
    each block, and their order, which ECB ignores); a last part block is left as it is"""
    n = len(data) // 8 * 8
    return des(pic).decrypt(data[:n][::-1])[::-1] + data[n:]


def encrypt(pic, data):
    n = len(data) // 8 * 8
    return des(pic).encrypt(data[:n][::-1])[::-1] + data[n:]


def find(folder, *names):
    """the first of names in folder, or in a folder cvsgd in it as MAME keeps a set's CHD"""
    for name in names:
        for path in (folder / name, *sorted(folder.glob("cvsgd*/" + name))):
            if path.is_file():
                return path
    sys.exit(f"put {' or '.join(names)} in {folder}")


def read_pic(folder):
    return pic_file(find(folder, *PICS))


def pic_file(path):
    """the PIC's bytes, from the PIC or a set's zip that holds it"""
    path = Path(path)
    if path.suffix.lower() != ".zip":
        return path.read_bytes()
    with zipfile.ZipFile(path) as z:
        if PIC not in z.namelist():
            sys.exit(f"{path} has no {PIC}")
        return z.read(PIC)


def read_image(folder):
    """the decrypted image, from SNKGD_SL.BIN as the GD-ROM has it (or one decrypted already)"""
    path = find(folder, CHD, GAME)
    game = disc_files(path)[1].get(GAME) if path.name == CHD else path.read_bytes()
    if game is None:
        sys.exit(f"{path} has no {GAME}")
    sha = hashlib.sha1(game).hexdigest()
    if sha == SHA1:
        return game
    if sha != DISC_SHA1:
        sys.exit(f"{path.name}'s {GAME} is not the one this source builds (SHA-1 {DISC_SHA1})")
    return decrypt(read_pic(folder), game)


def read_eprom(path):
    """the original's cartridge's programs, from MAME's set"""
    with zipfile.ZipFile(path) as z:
        if EPROM not in z.namelist():
            sys.exit(f"{path} has no {EPROM}")
        data = z.read(EPROM)
    if hashlib.sha1(data).hexdigest() != EPROM_SHA1:
        sys.exit(f"{path}'s {EPROM} is not the one this source builds (SHA-1 {EPROM_SHA1})")
    return data


def io6149(image, place=IO6149):
    """the I/O controller's program, as C initialisers"""
    at, size = place
    data = image[at:at + size]
    return ",\n".join(", ".join(f"0x{b:02x}" for b in data[i:i + 16]) for i in range(0, size, 16)) + "\n"


def main():
    args = sys.argv[1:]
    if args[:1] == ["--encrypt"] and len(args) == 4:
        folder, image, out = Path(args[1]), Path(args[2]), Path(args[3])
        data = encrypt(read_pic(folder), image.read_bytes())
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(data)
        sha = hashlib.sha1(data).hexdigest()
        if sha != DISC_SHA1:
            sys.exit(f"{args[3]} is not the GD-ROM's {GAME}")
        print(f"{args[3]} is the GD-ROM's {GAME}: SHA-1 {sha}")
        return
    if args[:1] == ["--io"] and len(args) == 3:
        folder, out = Path(args[1]), Path(args[2]) / "orig"
        cartridge = folder / CARTRIDGE
        text = io6149(read_eprom(cartridge), EPROM_IO6149) if cartridge.is_file() else io6149(read_image(folder))
        out.mkdir(parents=True, exist_ok=True)
        (out / "nla6149.h").write_text(text, newline="\n")
        print(f"the I/O controller's program written to {args[2]}/orig")
        return
    if len(args) != 2:
        sys.exit(__doc__)
    folder, out = Path(args[0]), Path(args[1])
    image = read_image(folder)
    if hashlib.sha1(image).hexdigest() != SHA1:
        sys.exit(f"{GAME} does not decrypt to the image this source builds: is {PIC} the set's?")
    (out / "link").mkdir(parents=True, exist_ok=True)
    (out / "link" / f"data_{DATA:06X}.bin").write_bytes(image[DATA:])
    (out / "orig").mkdir(parents=True, exist_ok=True)
    (out / "orig" / "nla6149.h").write_text(io6149(image), newline="\n")
    print(f"{GAME} decrypted; what the build takes from it is in {args[1]}/link and {args[1]}/orig")


if __name__ == "__main__":
    main()
