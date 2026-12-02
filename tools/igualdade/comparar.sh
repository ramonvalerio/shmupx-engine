#!/usr/bin/env bash
# Confere que um motor emula igual a outro: roda o jogo sem entradas até o quadro $QUADRO (padrão 3600) e compara o
# save state byte a byte. Cada motor roda duas vezes: conta só byte que é estável nas duas execuções de cada motor e
# diferente entre os motores (o que muda de uma execução para outra, como relógio e sobras de buffer, é ruído). Use em toda otimização que deveria dar o mesmo resultado: o SyncTest não pega
# diferença assim, porque os dois lados da dupla usam o mesmo motor.
#   bash tools/igualdade/comparar.sh <pasta do motor A> <pasta do motor B> <rom> [<rom>...]
set -euo pipefail
A=$1; B=$2; shift 2
aqui=$(cd "$(dirname "$0")" && pwd)
trabalho=${TRABALHO:-/d/tmp-build/igualdade}
roms=${ROMS:-'D:\ShmupXClient\roms'}
export TMP=/d/tmp-build TEMP=/d/tmp-build QUADRO=${QUADRO:-3600}
estado() {  # estado <motor> <rom> <nome>
  local d="$trabalho/$3-$2"; rm -rf "$d"; mkdir -p "$d"
  "$1/shmupx-engine.exe" "$2" -rompath "$roms" -homepath "$(cygpath -w "$1")" -state_directory "$(cygpath -w "$d")" \
    -cfg_directory "$(cygpath -w "$d")/cfg" -nvram_directory "$(cygpath -w "$d")/nv" -skip_gameinfo \
    -autoboot_script "$(cygpath -w "$aqui/salvar.lua")" -video none -sound none -nothrottle -window > /dev/null 2>&1
  echo "$d/$2/igual.sta"
}
for rom in "$@"; do
  a1=$(estado "$A" "$rom" a1); a2=$(estado "$A" "$rom" a2); b1=$(estado "$B" "$rom" b1); b2=$(estado "$B" "$rom" b2)
  python - "$rom" "$a1" "$a2" "$b1" "$b2" <<'PY'
import sys, zlib
rom = sys.argv[1]
a1, a2, b1, b2 = (zlib.decompress(open(f, 'rb').read()[32:]) for f in sys.argv[2:6])
if len({len(a1), len(a2), len(b1), len(b2)}) != 1:
    print(f'{rom}: DIFERENTE (tamanhos {len(a1)} e {len(b1)})')
    sys.exit()
diff = [i for i in range(len(a1)) if a1[i] != b1[i] and a1[i] == a2[i] and b1[i] == b2[i]]
ruido = sum(1 for i in range(len(a1)) if a1[i] != a2[i] or b1[i] != b2[i])
if diff:
    print(f'{rom}: DIFERENTE em {len(diff)} bytes estáveis, a partir de {hex(diff[0])}')
else:
    print(f'{rom}: igual ({len(a1)} bytes; {ruido} variam de uma execução para outra)')
PY
done
