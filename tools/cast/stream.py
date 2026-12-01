"""Lê o stream.bin da transmissão da partida (docs/TRANSMISSAO.md).

    python stream.py info <stream.bin>                 cabeçalho, quadros, quadros-chave
    python stream.py cut <stream.bin> <saida> <n>      cabeçalho + tudo a partir do n-ésimo KEYMARK (0 = primeiro)
"""
import struct
import sys

REC_INPUT, REC_KEYMARK, REC_KEYDATA, REC_END = 1, 2, 3, 4


def header(data):
    magic, proto, version, romhash, key_size, ports, dynfields, namelen = struct.unpack_from("<IIIIIHHB", data, 0)
    if magic != 0x53435853:
        raise SystemExit("não é um stream.bin (SXCS)")
    name = data[25:25 + namelen].decode()
    return {"protocol": proto, "version": f"{version:08x}", "romhash": f"{romhash:08x}", "key_size": key_size,
            "ports": ports, "dynfields": dynfields, "game": name}, 25 + namelen


def records(data, pos):
    while pos + 5 <= len(data):
        kind, latch = struct.unpack_from("<BI", data, pos)
        start = pos
        if kind == REC_INPUT:
            if pos + 6 > len(data):
                return
            n = data[pos + 5]
            pos += 6 + n * 9
        elif kind in (REC_KEYMARK, REC_END):
            pos += 5
        elif kind == REC_KEYDATA:
            if pos + 17 > len(data):
                return
            packed = struct.unpack_from("<I", data, pos + 13)[0]
            pos += 17 + packed
        else:
            raise SystemExit(f"registro desconhecido {kind} em {start}")
        if pos > len(data):
            return
        yield kind, latch, start, pos


def info(path):
    data = open(path, "rb").read()
    head, pos = header(data)
    print(head)
    inputs = changes = 0
    first = last = None
    for kind, latch, start, end in records(data, pos):
        if kind == REC_INPUT:
            inputs += 1
            changes += data[start + 5]
            first = latch if first is None else first
            last = latch
        elif kind == REC_KEYMARK:
            print(f"KEYMARK quadro {latch} em {start}")
        elif kind == REC_KEYDATA:
            crc, raw, packed = struct.unpack_from("<III", data, start + 5)
            print(f"KEYDATA quadro {latch}: crc {crc:08x}, {raw} -> {packed} bytes")
        elif kind == REC_END:
            print(f"END quadro {latch}")
    print(f"quadros {first}..{last} ({inputs} INPUT, {changes} mudanças de porta), {len(data)} bytes")


def cut(path, out, index):
    data = open(path, "rb").read()
    _, pos = header(data)
    marks = [start for kind, _, start, _ in records(data, pos) if kind == REC_KEYMARK]
    if index >= len(marks):
        raise SystemExit(f"só há {len(marks)} KEYMARK")
    open(out, "wb").write(data[:pos] + data[marks[index]:])
    print(f"{out}: cabeçalho + a partir do byte {marks[index]}")


if __name__ == "__main__":
    if len(sys.argv) >= 3 and sys.argv[1] == "info":
        info(sys.argv[2])
    elif len(sys.argv) >= 5 and sys.argv[1] == "cut":
        cut(sys.argv[2], sys.argv[3], int(sys.argv[4]))
    else:
        raise SystemExit(__doc__)
