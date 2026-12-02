# Perfil do motor

Duas medidas, da mais simples à mais fina:

1. `SHMUPX_PROFILE=1 shmupx-engine <rom> -bench 60`: tempo de cada CPU, do som de cada dispositivo e do desenho de cada
   tela, em ms por quadro de 60 Hz (`patches/0019`). O som de um dispositivo atualizado dentro de uma CPU conta nos dois.
2. `python tools/perfil/amostrar.py <exe> <segundos> <saida.txt> -- <rom> ...`: perfil por amostragem, por função do
   motor (o executável traz a tabela de símbolos). Com `<saida>.pkl` e o `capstone` (pip) dá para ver a instrução quente
   dentro de uma função. Foi o que mostrou o ESP com ~25% do quadro do `dariusg` e o STOP do 68000 refeito a cada 4
   ciclos (`patches/0021` e `0022`).

Com a máquina ocupada as medidas variam muito: compare motores alternando as execuções e use o mínimo ou a mediana.
