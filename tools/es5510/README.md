# ESP (ES5510) mais leve, com o mesmo resultado

O patch `0021` troca o laço do ESP da Taito F3 por duas versões mais leves, que deixam o ESP exatamente no mesmo
estado que o `execute_run` do upstream:

- `run_program` (no patch): qualquer programa, ~1,6x mais rápido.
- `run_dariusg` (`src/emu/es5510_programas.ipp`, gerado): o programa que o Darius Gaiden carrega no boot (89 instruções,
  um reverb; o mesmo do começo ao fim da partida). É o corpo do `run_program` repetido por instrução, com a instrução
  como constante, ~3,3x mais rápido que o original. Só roda quando o programa carregado é idêntico a
  `programas/dariusg.bin`; qualquer outro vai para o `run_program`.

```sh
bash tools/es5510/comparar.sh 400 150    # precisa do gh e do g++ (MSYS2 mingw64)
```

Compara, amostra por amostra, todos os campos, os GPRs e a DRAM: programas aleatórios no `run_program` e cada programa
de `programas/` com estados aleatórios na versão gerada. Saída esperada: `iguais: ...` nos dois. Um defeito plantado
aparece como `DIFERENTE: caso N amostra M campo X`.

Ao mudar o `run_program` no patch, gere de novo a versão especializada (a partir do `es5510.cpp` com os patches) e rode
o teste:

```sh
python tools/es5510/gerar_programa.py <es5510.cpp com os patches> tools/es5510/programas/dariusg.bin dariusg \
  src/emu/es5510_programas.ipp
```

Para outro jogo: salve um estado no meio da partida, tire as 160 instruções do ESP do estado (1280 bytes) e gere uma
função `run_<jogo>` (declarar no `es5510.h` e chamar no `run_once`).

No programa do Darius Gaiden (i7, mínimo de várias execuções): original 2,14 µs por amostra, `run_program` 1,38,
`run_dariusg` 0,64.
