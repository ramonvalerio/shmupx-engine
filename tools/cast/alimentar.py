"""Faz o papel do relay num teste local: copia o stream.bin de quem joga para quem assiste enquanto ele
cresce, como quem entra no meio da partida (cabeçalho + tudo desde o último quadro-chave completo).

    python alimentar.py <stream.bin de quem joga> <stream.bin de quem assiste> [segundos até entrar] [atraso ms]
"""
import os
import struct
import sys
import time

from stream import REC_KEYDATA, REC_KEYMARK, header, records


def main():
    src, dst = sys.argv[1], sys.argv[2]
    wait = float(sys.argv[3]) if len(sys.argv) > 3 else 0.0
    delay = float(sys.argv[4]) / 1000 if len(sys.argv) > 4 else 0.25
    while not os.path.exists(src):
        time.sleep(0.1)
    time.sleep(wait)
    # entrar: o último KEYMARK cujo KEYDATA já chegou inteiro
    while True:
        data = open(src, "rb").read()
        try:
            _, hlen = header(data)
        except Exception:
            time.sleep(0.2)
            continue
        marks, ready = {}, None
        for kind, latch, start, _ in records(data, hlen):
            if kind == REC_KEYMARK:
                marks[latch] = start
            elif kind == REC_KEYDATA and latch in marks:
                ready = marks[latch]
        if ready is not None:
            break
        time.sleep(0.2)
    print(f"entrou no byte {ready}", flush=True)
    with open(dst, "wb") as out:
        out.write(data[:hlen] + data[ready:])
        out.flush()
        sent = len(data)
        idle = 0
        # quem joga pode ficar parado na tela de resultado (o plugin pausa) até fechar o jogo
        while idle < 180 / delay:
            time.sleep(delay)
            size = os.path.getsize(src)
            if size > sent:
                with open(src, "rb") as f:
                    f.seek(sent)
                    chunk = f.read(size - sent)
                out.write(chunk)
                out.flush()
                sent += len(chunk)
                idle = 0
            else:
                idle += 1
    print(f"fim: {sent} bytes", flush=True)


if __name__ == "__main__":
    main()
