#!/usr/bin/env bash
# Confere que um motor emula igual a outro: roda o jogo sem entradas até o quadro $QUADRO (padrão 3600) e compara o
# save state byte a byte. O motor A roda duas vezes: o que muda entre duas execuções dele (relógio, sobras de
# buffer) é ruído e fica de fora. Use em toda otimização que deveria dar o mesmo resultado: o SyncTest não pega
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
  a1=$(estado "$A" "$rom" a1); a2=$(estado "$A" "$rom" a2); b=$(estado "$B" "$rom" b)
  python - "$rom" "$a1" "$a2" "$b" <<'PY'
import sys, zlib
rom = sys.argv[1]
a1, a2, b = (zlib.decompress(open(f, 'rb').read()[32:]) for f in sys.argv[2:5])
ruido = {i for i in range(len(a1)) if a1[i] != a2[i]}
# o ruído vem em blocos: ignora também a vizinhança de cada byte que variou entre as duas execuções de A
perto = {j for i in ruido for j in range(i - 64, i + 65)}
diff = [i for i in range(min(len(a1), len(b))) if a1[i] != b[i] and i not in perto]
if len(a1) != len(b):
    print(f'{rom}: DIFERENTE (tamanho {len(a1)} x {len(b)})')
elif diff:
    print(f'{rom}: DIFERENTE em {len(diff)} bytes fora do ruído, a partir de {hex(diff[0])}')
else:
    print(f'{rom}: igual ({len(a1)} bytes; {len(ruido)} variam entre duas execuções do motor A)')
PY
done
