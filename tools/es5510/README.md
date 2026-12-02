# Teste do ESP (ES5510)

O patch `0021` roda o programa do ESP da Taito F3 numa função própria e mais leve (`run_program`). Este teste
confere que ela deixa o ESP exatamente no mesmo estado que o `execute_run` do upstream: gera programas e estados
aleatórios (registradores comuns e especiais, linhas de atraso pequenas para forçar colisões na DRAM), roda
amostra por amostra pelos dois caminhos e compara todos os campos, os GPRs e a DRAM.

```sh
bash tools/es5510/comparar.sh 400 150    # casos e amostras por caso; precisa do gh e do g++ (MSYS2 mingw64)
```

Saída esperada: `iguais: 400 casos x 150 amostras`. Ao mudar o `run_program`, rode de novo; um defeito plantado
(por exemplo, trocar o tipo de um registrador especial) aparece como `DIFERENTE: caso N amostra M campo X`.

No programa real do Darius Gaiden (89 instruções por amostra, um reverb), o `run_program` levou 1,56 µs por
amostra contra 2,37 µs do `execute_run` (i7, mínimo de 8 execuções).
