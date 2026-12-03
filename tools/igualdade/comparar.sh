#!/usr/bin/env bash
# Confere que um motor emula igual a outro: roda o jogo até o quadro $QUADRO (padrão 3600) nos dois, duas vezes cada,
# e compara o save state byte a byte e os registradores das CPUs a cada quadro, mostrando o que difere. Com JOGAR=1 as
# entradas vêm de rodar.lua (ficha, start, direções e tiros iguais nos dois); com VOLTAR=1, além disso, o jogo volta por
# save state a cada 120 quadros e as imagens tiradas depois de cada volta têm que ser idênticas.
# Conta só o byte estável nas duas execuções de cada motor; campos não inicializados (lista em diferenca.py) ficam de
# fora. Windows (MSYS2) e Linux.
#   bash tools/igualdade/comparar.sh <pasta ou executável do motor A> <do motor B> <rom> [<rom>...]
set -euo pipefail
A=$1; B=$2; shift 2
aqui=$(cd "$(dirname "$0")" && pwd)
if command -v cygpath > /dev/null; then
  nativo() { cygpath -w "$1"; }
  trabalho=${TRABALHO:-/d/tmp-build/igualdade}; roms=${ROMS:-'D:\ShmupXClient\roms'}
  export TMP=/d/tmp-build TEMP=/d/tmp-build
else
  nativo() { echo "$1"; }
  trabalho=${TRABALHO:-$aqui/../../mame/local/igualdade}; roms=${ROMS:-$aqui/../..}
fi
export QUADRO=${QUADRO:-3600}
python=$(command -v python3 || command -v python)
exe() { if [ -d "$1" ]; then ls "$1"/shmupx-engine* | head -1; else echo "$1"; fi; }
A=$(realpath "$(exe "$A")"); B=$(realpath "$(exe "$B")")
rodar() {
  local d="$trabalho/$3-$2"; rm -rf "$d"; mkdir -p "$d"
  local itens=(); [ "$3" = b1 ] && itens=(ITENS="$(nativo "$d/itens.txt")")
  (cd "$(dirname "$1")" && env REGISTROS="$(nativo "$d/reg.txt")" "${itens[@]}" "$1" "$2" -rompath "$roms" \
    -state_directory "$(nativo "$d")" -snapshot_directory "$(nativo "$d/snap")" -cfg_directory "$(nativo "$d/cfg")" \
    -nvram_directory "$(nativo "$d/nv")" -skip_gameinfo -autoboot_script "$(nativo "$aqui/rodar.lua")" \
    -video none -sound none -nothrottle -window > "$d/saida.log" 2>&1) || true
}
for rom in "$@"; do
  rodar "$A" "$rom" a1 & rodar "$A" "$rom" a2 & rodar "$B" "$rom" b1 & rodar "$B" "$rom" b2 & wait
  faltam=$(for x in a1 a2 b1 b2; do [ -s "$trabalho/$x-$rom/$rom/igual.sta" ] || echo "$x"; done | tr '\n' ' ')
  if [ -n "$faltam" ]; then echo "$rom: FALHOU, sem estado no quadro $QUADRO em: $faltam(logs em $trabalho)"; continue; fi
  for x in a2 b1 b2; do
    if d=$(cmp "$trabalho/a1-$rom/reg.txt" "$trabalho/$x-$rom/reg.txt" 2>&1); then echo "$rom: registradores a1 = $x"
    else echo "$rom: registradores a1 DIFERENTE de $x, ${d/*line/quadro}"; fi
  done
  if [ -n "${VOLTAR:-}" ]; then
    for x in a2 b1; do
      echo "$rom: imagens a1 x $x: $(find "$trabalho/a1-$rom/snap" -name '*.png' | wc -l) imagens, $(diff -rq "$trabalho/a1-$rom/snap" "$trabalho/$x-$rom/snap" | wc -l) diferentes"
    done
  fi
  "$python" "$aqui/diferenca.py" "$rom" "$trabalho/b1-$rom/itens.txt" "$trabalho"/{a1,a2,b1,b2}-"$rom/$rom/igual.sta"
done
