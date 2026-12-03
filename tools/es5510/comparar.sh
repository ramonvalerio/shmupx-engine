#!/usr/bin/env bash
# Compara o run_program do ShmupX (patches 0020 e 0021) com o execute_run do upstream: programas e estados
# aleatórios do ESP, estado completo igual depois de cada amostra. Precisa do gh e do g++ (MSYS2 mingw64).
#   bash tools/es5510/comparar.sh [casos] [amostras]
set -euo pipefail
raiz=$(cd "$(dirname "$0")/../.." && pwd)
tag=$(sed -n 's/^GROOVYMAME_TAG=//p' "$raiz/upstream.env")
trabalho=${TRABALHO:-/d/tmp-build/es5510-comparar}
rm -rf "$trabalho" && mkdir -p "$trabalho/up/src/devices/cpu/es5510"
cd "$trabalho/up"
for f in es5510.cpp es5510.h; do
  gh api "repos/antonioginer/GroovyMAME/contents/src/devices/cpu/es5510/$f?ref=$tag" -H "Accept: application/vnd.github.raw" \
    > "src/devices/cpu/es5510/$f"
done
mkdir -p ../novo && cp -r src ../novo/ && cd ../novo
for p in "$raiz"/patches/0020-*.patch "$raiz"/patches/0021-*.patch; do git apply --whitespace=nowarn "$p"; done
cd ..
python "$raiz/tools/es5510/gerar.py" up/src/devices/cpu/es5510/es5510.cpp up/src/devices/cpu/es5510/es5510.h \
  novo/src/devices/cpu/es5510/es5510.cpp novo/src/devices/cpu/es5510/es5510.h "$raiz/src/emu/es5510_programas.ipp" comparar.cpp
cp "$raiz/tools/es5510/principal.inc" .
export PATH="/c/msys64/mingw64/bin:$PATH"
g++ -std=c++17 -O2 -w -o comparar.exe comparar.cpp
echo "programas aleatórios (run_program):"
./comparar.exe "${1:-400}" "${2:-150}"
for p in "$raiz"/tools/es5510/programas/*.bin; do
  echo "programa $(basename "$p" .bin) com estados aleatórios (versão gerada):"
  PROGRAMA="$(cygpath -w "$p")" ./comparar.exe "${1:-400}" "${2:-150}"
done
