# Mesmo resultado que o motor anterior

Otimização de emulação (como `patches/0021` e `0022`) tem que deixar o jogo exatamente igual. O SyncTest não basta:
ele compara o motor com ele mesmo. Este teste roda o jogo sem entradas até o quadro `QUADRO` (padrão 3600, ~1 minuto
de demonstração) no motor de antes e no novo e compara o save state byte a byte, descontando o que varia entre duas
execuções do mesmo motor.

```sh
bash tools/igualdade/comparar.sh <motor antes> <motor novo> dariusg batsugun sonicwi2
```

Foi o que achou o primeiro `0022` errado: pulava o STOP já na instrução anterior a ele, e o Darius Gaiden saía da
emulação original a partir do quadro ~340 (som diferente, depois o resto). Para achar o primeiro quadro em que uma CPU
diverge, registre os registradores dela a cada quadro por Lua (`manager.machine.devices[tag].state`) nos dois motores.
