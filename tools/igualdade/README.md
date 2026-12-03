# Mesmo resultado que o motor anterior

Otimização de emulação (como `patches/0021`, `0022` e `0024`) tem que deixar o jogo exatamente igual. O SyncTest não
basta: ele compara o motor com ele mesmo. Este teste roda o jogo até o quadro `QUADRO` (padrão 3600) no motor de antes e
no novo, duas vezes cada, e compara o save state byte a byte, mostrando o nome dos itens que diferem. Fica de fora o que
varia entre duas execuções do mesmo motor e os campos que o MAME guarda sem inicializar (lista em `diferenca.py`: FPU e
MMU do 68k, `m_shared_data2` do Z80, cartão de memória da Neo Geo sem cartão, parâmetro de timer parado e o
`mac_overflow` do ESP antes da primeira amostra, quando o valor não é 0 nem 1).

```sh
bash tools/igualdade/comparar.sh <motor antes> <motor novo> dariusg batsugun sonicwi2
JOGAR=1 QUADRO=10800 bash tools/igualdade/comparar.sh <motor antes> <motor novo> dariusg
VOLTAR=1 QUADRO=9000 bash tools/igualdade/comparar.sh <motor antes> <motor novo> dariusg bgaregga ddonpach
```

Os quatro motores rodam ao mesmo tempo com `rodar.lua`, cada um com as próprias pastas de cfg, NVRAM, estados e imagens.
Em todo modo os registradores de cada CPU (PC, SP, D0, D1, A0, SR) são gravados a cada quadro e comparados; o script
mostra o primeiro quadro em que divergem.

- Sem variável: sem entradas (demonstração).
- `JOGAR=1`: ficha, start, direções e tiros por script, os mesmos nos dois motores.
- `VOLTAR=1`: joga como `JOGAR`, volta 60 quadros por save state a cada 120 e tira três imagens depois de cada volta; as
  imagens têm que ser idênticas. Foi o que achou o `0026` incompleto (o caminho de desenho do `tilemap_t::draw` ficava com
  tiles velhos em `bgaregga` e `ddonpach`).
- Windows (MSYS2) e Linux. `ROMS` e `TRABALHO` trocam as pastas dos ROMs e de trabalho; o motor pode ser a pasta ou o
  executável.

Foi o que achou o primeiro `0022` errado: pulava o STOP já na instrução anterior a ele, e o Darius Gaiden saía da
emulação original a partir do quadro ~340 (som diferente, depois o resto).
