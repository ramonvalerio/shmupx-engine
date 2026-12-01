# Transmissão da partida (modo telespectador)

Quem joga uma partida (ranked ou treino) no ShmupX Engine pode ser assistido por outros jogadores sem
vídeo. O motor de quem assiste refaz a partida no próprio PC, com os mesmos ROMs, a partir dos controles
de quem joga, como no Fightcade. A imagem e o som são os do motor de quem assiste: 60 fps nativos, sem
compressão.

## Como funciona

`-shmupx_cast_out <pasta>` (quem joga): o motor grava em `<pasta>/stream.bin`, um arquivo que só cresce:

1. a cada quadro, os valores das portas de entrada travados naquele quadro (o mesmo ponto em que o
   `-record` do MAME grava). Só as portas que mudaram, uns poucos bytes por quadro;
2. a cada ~15 s, um **quadro-chave**: o estado inteiro da máquina numa fronteira de quadro estável, a
   mesma da dupla online (`docs/NETPLAY.md`). Inclui o calendário dos relógios, a lista de quanta do
   escalonador, o estado vivo dos controles, os valores das portas e o último valor dos campos dinâmicos.

O jogo de quem joga não muda: o laço continua o offline e as portas são as que ele mesmo calculou. A
gravação no disco e a compressão do quadro-chave rodam em outra thread. Guardar o quadro-chave custa o mesmo
que um quadro da dupla (~0,1-0,3 ms a cada 15 s). Erro de gravação só desliga a transmissão, sem afetar a
partida.

`-shmupx_cast_in <pasta>` (quem assiste): o motor lê `<pasta>/stream.bin`, ao qual o Client vai
acrescentando o que chega da rede:

1. espera o primeiro quadro-chave, carrega o estado e põe nas portas, quadro a quadro, os valores
   gravados (como o `-playback` do MAME). Nada do controle local entra no jogo;
2. em cada quadro-chave de quem joga, chega à mesma fronteira estável e compara o CRC do próprio estado
   com o de quem joga. Se divergir (`desync`), carrega o quadro-chave e segue dali;
3. mantém ~1,5 s de folga (90 quadros recebidos à frente). Com mais de 3 s, ao entrar no meio da partida
   ou depois de uma espera, acelera sem som até voltar à folga (`catchup` / `live`): sem esperar o relógio,
   mas desenhando todo quadro (o avanço rápido do MAME pula quadros sem desenhar, e drivers como o da PGM
   mudam o estado do jogo ao desenhar). Sem dados, espera
   (`buffering`) e só volta com metade da folga;
4. quando quem joga fecha o jogo (`END`), a imagem fica no último quadro (`ended`).

Quem assiste fica travado como na dupla: sem estado inicial ranked, estados salvos, menus, cheats, DIP
switches ou NVRAM do disco.

Um jogo sem save state (`truxton`, `zerowing`) não tem quadro-chave e não pode ser transmitido. O motor
avisa (`no_save_state`) e quem joga segue normal.

## Arquivo `stream.bin`

Little-endian. Cabeçalho:

| Bytes | O quê |
|---|---|
| 4 | `SXCS` (`0x53435853`) |
| 4 | protocolo (1) |
| 4 | versão do motor (CRC do build) |
| 4 | hash dos ROMs (o mesmo da dupla) |
| 4 | tamanho do quadro-chave |
| 2 | portas de entrada |
| 2 | campos dinâmicos |
| 1 + n | nome do jogo |

Registros (1 byte de tipo, quadro `u32`):

| Tipo | Conteúdo |
|---|---|
| 1 `INPUT` | `n u8`, `n x (porta u8, padrão u32, digital u32)`: todo quadro, só as portas que mudaram |
| 2 `KEYMARK` | quadro-chave tirado na fronteira logo depois deste quadro |
| 3 `KEYDATA` | `crc u32, tamanho u32, comprimido u32, dados zlib`: chega depois do `KEYMARK` |
| 4 `END` | quem joga fechou o jogo |

Quem assiste pode começar a ler em qualquer `KEYMARK`, desde que receba o cabeçalho antes: é assim que o
relay manda a partida para quem entra no meio. Versão do motor, ROMs ou jogo diferentes encerram com
`version_mismatch`, `rom_mismatch` ou `game_mismatch`.

## Eventos para o Client

Linhas `SHMUPX_CAST {json}` na saída padrão:

- quem joga: `cast_out` (`game`, `key_bytes`, `ports`) e `cast_end` (`latches`, `keyframes`, `write_failed`);
- quem assiste: `cast_in`, `waiting` (sem quadro-chave ainda), `synced`, `buffering`, `playing`, `catchup`,
  `live`, `desync`, `ended` e `summary` (`desyncs`, `loads`);
- os dois: `error` com `reason` (`no_save_state`, `open_failed`, `version_mismatch`, `rom_mismatch`,
  `game_mismatch`, `state_mismatch`, `bad_stream`, `stream_gap`, `keyframe_corrupt`, `keyframe_load_failed`).

## Testar

`python tools/cast/testar.py --motor dist/teste --jogos ddonpach sonicwi2 --segundos 90 --entrar 25`
roda quem joga (ranked com entradas geradas, `-shmupx_netplay_autoinput`) e quem assiste ao mesmo tempo.
O `alimentar.py` faz o papel do relay: quem assiste entra no meio, desde o último quadro-chave completo,
e recebe o resto enquanto o arquivo cresce. O teste passa se quem assiste sincroniza, chega ao fim
(`ended`) e não tem `desync` nem `error`. `tools/cast/stream.py` lista os registros de um `stream.bin` e
corta o arquivo a partir de um quadro-chave.

O teste ponta a ponta com o Client (envio, relay e recepção de verdade) fica no Client:
`steam::transmissao::tests::transmissao_ponta_a_ponta` (ignorado; precisa do `shmupx-cast` local).
