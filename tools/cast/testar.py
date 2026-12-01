"""Testa a transmissão da partida: quem joga (ranked, entradas geradas) e quem assiste ao mesmo tempo,
com o alimentar.py no papel do relay (quem assiste entra no meio, desde o último quadro-chave).

    python tools/cast/testar.py --motor dist/cast-teste --jogos ddonpach sonicwi2 --segundos 90 --entrar 25

Quem joga fecha pelo comando `sair` do plugin (como o Client) depois de --segundos; quem assiste tem
que sincronizar, não divergir (`desync`) e chegar ao fim (`ended`).
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time

AQUI = os.path.dirname(os.path.abspath(__file__))


def eventos(caminho):
    saida = []
    if os.path.exists(caminho):
        for linha in open(caminho, encoding="utf-8", errors="replace"):
            if linha.startswith("SHMUPX_CAST "):
                saida.append(json.loads(linha[len("SHMUPX_CAST "):]))
    return saida


def testar(motor, roms, jogo, segundos, entrar, video):
    exe = os.path.join(motor, "shmupx-engine.exe")
    tmp = os.path.join(tempfile.gettempdir(), "shmupx-cast-teste", jogo)
    shutil.rmtree(tmp, ignore_errors=True)
    pastas = {n: os.path.join(tmp, n) for n in ("jogador", "espectador", "dados")}
    for p in pastas.values():
        os.makedirs(p)
    comum = ["-rompath", roms, "-cfg_directory", pastas["dados"], "-nvram_directory", pastas["dados"],
             "-inipath", pastas["dados"], "-skip_gameinfo", "-window", "-plugin", "shmupx"]
    if not video:
        comum += ["-video", "none", "-sound", "none"]
    stream_out = os.path.join(pastas["jogador"], "stream.bin")
    stream_in = os.path.join(pastas["espectador"], "stream.bin")
    with open(os.path.join(tmp, "jogador.txt"), "wb") as sj, open(os.path.join(tmp, "espectador.txt"), "wb") as se, \
            open(os.path.join(tmp, "alimentar.txt"), "wb") as sa:
        jogador = subprocess.Popen([exe, jogo, *comum, "-shmupx_ranked", "-shmupx_cast_out", pastas["jogador"], "-shmupx_netplay_autoinput"],
                                   cwd=motor, stdin=subprocess.PIPE, stdout=sj, stderr=subprocess.STDOUT)
        alimentar = subprocess.Popen([sys.executable, os.path.join(AQUI, "alimentar.py"), stream_out, stream_in, str(entrar)], stdout=sa, stderr=subprocess.STDOUT)
        espectador = subprocess.Popen([exe, jogo, *comum, "-shmupx_cast_in", pastas["espectador"]],
                                      cwd=motor, stdin=subprocess.PIPE, stdout=se, stderr=subprocess.STDOUT)
        time.sleep(segundos)
        jogador.stdin.write(b"sair\n")
        jogador.stdin.flush()
        try:
            jogador.wait(30)
        except subprocess.TimeoutExpired:
            jogador.kill()
        # quem assiste chega ao fim (ended) com a folga de ~1,5 s mais o que estiver atrasado
        limite = time.time() + 60
        while time.time() < limite and not any(e.get("event") in ("ended", "error") for e in eventos(os.path.join(tmp, "espectador.txt"))):
            time.sleep(0.5)
        espectador.kill()
        alimentar.kill()
    ej = eventos(os.path.join(tmp, "jogador.txt"))
    ee = eventos(os.path.join(tmp, "espectador.txt"))
    for e in ej:
        print("  jogador:", json.dumps(e))
    for e in ee:
        print("  assiste:", json.dumps(e))
    subprocess.run([sys.executable, os.path.join(AQUI, "stream.py"), "info", stream_out])
    fim = next((e for e in ee if e.get("event") == "ended"), None)
    desyncs = sum(1 for e in ee if e.get("event") == "desync")
    erros = [e for e in ee + ej if e.get("event") == "error"]
    ok = fim is not None and desyncs == 0 and not erros and any(e.get("event") == "synced" for e in ee)
    return ok, desyncs, fim


def main():
    a = argparse.ArgumentParser()
    a.add_argument("--motor", default=os.path.join(AQUI, "..", "..", "dist", "teste"))
    a.add_argument("--roms", default=r"C:\Program Files\ShmupX\roms")
    a.add_argument("--jogos", nargs="+", default=["ddonpach"])
    a.add_argument("--segundos", type=float, default=90)
    a.add_argument("--entrar", type=float, default=20)
    a.add_argument("--video", action="store_true")
    args = a.parse_args()
    motor = os.path.abspath(args.motor)
    resultado = []
    for jogo in args.jogos:
        print(f"== {jogo}", flush=True)
        ok, desyncs, fim = testar(motor, args.roms, jogo, args.segundos, args.entrar, args.video)
        resultado.append((jogo, ok, desyncs, fim))
    print()
    for jogo, ok, desyncs, fim in resultado:
        print(f"{jogo:12} {'OK' if ok else 'FALHOU'}  desyncs={desyncs}  fim={fim}")
    sys.exit(0 if all(r[1] for r in resultado) else 1)


if __name__ == "__main__":
    main()
