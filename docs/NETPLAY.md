# Treino em dupla online (`-shmupx_netplay`)

Dois jogadores, cada um no seu PC, jogam o mesmo jogo como jogador 1 e jogador 2. Só no modo treino: a
dupla não vale ranking nem gasta ficha. O Client abre o motor nos dois PCs depois que o convite é aceito.

## Como funciona

O motor roda o jogo nos dois PCs ao mesmo tempo e troca só os controles (rollback, como no GGPO):

1. A cada quadro o motor lê o controle local e já o envia ao parceiro (antes de refazer quadros, para
   chegar mais cedo), guarda o estado da máquina e trava nas portas as entradas dos dois jogadores. A
   entrada do parceiro que ainda não chegou é prevista (a última que chegou).
2. Quando a entrada real chega e difere da prevista, o motor volta ao estado daquele quadro e refaz os
   quadros seguintes sem mostrar, sem som e sem esperar (no máximo 8 quadros). A tela é desenhada na
   memória mesmo assim: vários drivers mudam estado do jogo ao desenhar (rolagem, buffer de sprites).
3. O controle local entra no mesmo ponto que no jogo offline. O atraso de rede (`-shmupx_netplay_delay`)
   é 0 em conexões até ~130 ms de ida e volta; acima disso o motor põe 1 a 4 quadros para os rollbacks
   não ficarem longos.
4. Quem está na frente desacelera um pouco a cada quadro (até 4,5 ms), sem pular quadros: os dois
   ficam no mesmo quadro sem engasgo.
5. A cada 30 quadros confirmados os dois comparam o CRC do estado inteiro. Se divergir (desync), o
   anfitrião manda o estado dele e o convidado carrega e refaz os quadros até o presente.
6. O começo da partida usa o mesmo envio: o convidado começa do estado do anfitrião (NVRAM, relógio e o
   resto iguais). Antes disso os dois lados executam os timers do instante zero da máquina, para o estado
   inicial não levar evento pendente. DIP switches ficam no padrão, sem NVRAM salva, sem save state,
   pausa, menu, reset ou avanço rápido.
7. Todo carregamento de estado descarta os eventos pendentes das linhas de entrada das CPUs (IRQ, RESET):
   eles são da linha do tempo descartada e não entram no save state. Sem isso a fila da linha ficava
   presa e a linha só voltava a funcionar ao encher (32 eventos), em momentos diferentes nos dois PCs.

O som dos quadros refeitos não vai para a placa de som (o jogador já ouviu esse trecho).

## Opções

| Opção | O quê |
|---|---|
| `-shmupx_netplay host\|guest` | anfitrião (jogador 1, quem convidou) ou convidado (jogador 2) |
| `-shmupx_netplay_port N` | porta UDP local (0 = qualquer uma) |
| `-shmupx_netplay_peer a:p,b:p` | endereços do parceiro (rede local, IP público visto pelo STUN); o primeiro que responde vale |
| `-shmupx_netplay_key K` | chave da sessão (pacotes de outra sessão são ignorados) |
| `-shmupx_netplay_delay N` | atraso local em quadros (-1 = automático) |
| `-shmupx_netplay_autoinput` | testes: entradas geradas no lugar do controle |
| `-shmupx_netplay_simulate d,j,p` | testes: atraso de ida (ms), variação (ms) e perda (%) simulados |
| `-shmupx_synctest N` | teste de determinismo (abaixo) |
| `-shmupx_netplay_dump <pasta>` | diagnóstico: compara o CRC a cada quadro e, no desync, grava na pasta o estado divergente (`desync_<quadro>_<lado>.bin`) e o mapa dos itens (`items.txt`) |

Os dois motores precisam ser do mesmo build e ter os mesmos ROMs (o motor confere no aperto de mão).

## Eventos para o Client

Linhas `SHMUPX_NETPLAY {json}` na saída padrão:

- `connecting`, `connected` (`peer`, `rtt`), `state_send`, `running` (`delay`, `rtt`);
- `stats` a cada 5 s: `rtt`, `rollbacks`, `resimulated`, `max_rollback`, `stall_ms`, `desyncs`, `ahead`;
- `unstable` / `stable` (sem pacotes há 2,5 s), `desync` e `resynced`;
- `partner_gone` com `reason` (`partner_left` ou `timeout`): o parceiro saiu no meio da partida e o jogo
  segue neste PC (abaixo);
- `ended` com `reason`: `partner_left` e `timeout` (só antes do primeiro quadro), `connect_failed`,
  `version_mismatch`, `rom_mismatch`, `local_exit`, `no_save_state` e outros; `summary` no fim.

## Quando um dos dois sai

A janela de um jogador só fecha quando ele mesmo fecha o jogo. Se o parceiro fecha a janela (aviso `BYE`)
ou para de responder por 15 s no meio da partida, quem ficou continua jogando no mesmo lado (o anfitrião
como jogador 1, o convidado como jogador 2), com os mesmos controles, sem previsão, rollback nem atraso de
entrada; os controles de quem saiu ficam soltos. As travas da dupla continuam (sem menu, pausa ou save
state). Fechar a janela depois disso encerra o motor normalmente, sem `ended`.

## Certificação de um jogo

Um jogo só entra no treino em dupla depois de passar nos dois testes:

1. **SyncTest** (determinismo): `shmupx-engine <jogo> -shmupx_synctest 7 -video none -sound none -str 600`.
   Começa como a partida (guarda e carrega o estado inicial). A cada 8 quadros o motor volta de 1 a 7
   quadros, roda esses quadros com entradas erradas (como uma previsão errada da entrada do parceiro, às
   vezes com START ou COIN), carrega o estado de novo no mesmo ponto em que a partida faz o rollback
   (logo depois do último quadro errado, sem assentar) e refaz com as entradas certas, comparando o CRC
   de cada estado refeito com o da linha original, que nunca voltou. Pega também o que não entra no save state e "vaza" da linha descartada. Falha mostra o quadro e os itens do save state que divergiram
   (`{"event":"synctest","result":"fail",...,"items":"..."}`); sucesso, `"result":"ok"`.
2. **Teste longo entre dois motores**: anfitrião e convidado no mesmo PC (`127.0.0.1`), com
   `-shmupx_netplay_autoinput` e `-shmupx_netplay_simulate 40,10,2`, por 30 minutos: `desyncs` tem que
   ficar em 0, no máximo 1% dos rollbacks podem passar do tempo de um quadro (`slow_rollbacks`) e o
   percentil 95 do rollback (`rollback_p95_ms`) tem que ficar em até 60% do quadro. O tempo do rollback
   conta o carregamento do estado e os quadros refeitos. O resumo também traz a mediana
   (`rollback_p50_ms`), o tempo médio para guardar o estado (`avg_save_ms`), para carregar
   (`avg_load_ms`) e para refazer um quadro (`avg_resim_frame_ms`), e quantos rollbacks houve de cada
   profundidade, de 1 a 8 quadros (`depths`).

O script `tools/netplay/certificar.ps1` roda os dois.

## Situação dos jogos (2026-11-27)

Liberados primeiro (`NETPLAY_GAMES`, ver também a certificação no GitHub Actions abaixo): `sonicwi2`, `bgaregga`, `cawing`, `ddonpach`,
`batsugun` e `grindstm`. Os seis passaram no SyncTest (600 s) e ficaram com 0 desync em 30 minutos
entre dois motores (rede simulada 40,10,2), no motor nativo para Linux, com os seis pares rodando ao
mesmo tempo num Ryzen 7 7840HS:

| Jogo | Quadros | Desyncs | Rollback médio (quadros) | p95 (ms) | p99 (ms) | Acima de um quadro | Guardar (ms) | Carregar (ms) | Refazer um quadro (ms) |
|---|---|---|---|---|---|---|---|---|---|
| `sonicwi2` | 106535 | 0 | 3,5 | 5 | 6 | 0,01% | 0,09 | 0,16 | 0,92 |
| `bgaregga` | 107348 | 0 | 3,5 | 8 | 8 | 0,01% | 0,15 | 0,31 | 1,35 |
| `cawing` | 107348 | 0 | 3,5 | 4 | 4 | 0,01% | 0,06 | 0,14 | 0,74 |
| `ddonpach` | 103592 | 0 | 3,5 | 6 | 6 | 0,01% | 0,14 | 0,27 | 0,92 |
| `batsugun` | 107348 | 0 | 3,5 | 9 | 10 | 0,02% | 0,15 | 0,33 | 1,80 |
| `grindstm` | 107348 | 0 | 3,5 | 6 | 7 | 0,01% | 0,15 | 0,33 | 1,08 |

Os tempos são o pior dos dois lados. O quadro tem 16,8 ms; o RTT medido ficou em 113 a 119 ms.

Fora da dupla:

- `espgal2`, `mushisam`: falham no SyncTest. `truxton`, `zerowing`: sem save state.

### Certificação no GitHub Actions (2026-12-01)

`.github/workflows/certificar-dupla.yml` roda o `certificar.ps1` numa máquina Windows do GitHub por jogo (motor da
release `windows-latest`, ROMs do catálogo do Client), sem um jogo pesar no outro. Rodar com os jogos novos e alguns já
certificados como base: `gh workflow run certificar-dupla.yml -f jogos="sonicwi2 batsugun <rom>"`. A máquina é um pouco
mais lenta que o Ryzen 7 7840HS (refazer um quadro do `sonicwi2`: 1,17 ms contra 0,92 ms): o `batsugun` deu p95 de 12 ms
(9 ms no Ryzen), acima do limite de 10 ms.

Resultado de 2026-12-01 (motor d2060e7, SyncTest de 600 s ok e 0 desync em 30 minutos em todos; pior dos dois lados):

| Jogo | Acima de um quadro | p95 (ms) | p99 (ms) | Guardar (ms) | Carregar (ms) | Refazer um quadro (ms) | Situação |
|---|---|---|---|---|---|---|---|
| `sonicwi2` | 0,0% | 6 | 8 | 0,09 | 0,14 | 1,17 | base |
| `bgaregga` | 0,0% | 7 | 8 | 0,12 | 0,23 | 1,35 | base |
| `batsugun` | 0,1% | 12 | 13 | 0,15 | 0,30 | 2,25 | base (certificado no Ryzen) |
| `androdun` | 0,0% | 5 | 7 | 0,06 | 0,10 | 0,88 | liberado |
| `zedblade` | 0,0% | 7 | 8 | 0,09 | 0,14 | 1,18 | liberado |
| `raidendx` | 0,1% | 8 | 12 | 0,06 | 0,09 | 1,60 | liberado (quadro de 18 ms) |
| `samuraia` | 0,1% | 12 | 14 | 0,09 | 0,48 | 2,23 | liberado: igual ao `batsugun` na mesma máquina |
| `ddp3` | 8,1% | 18 | 21 | 0,85 | 0,96 | 2,78 | fora |
| `ket` | 19,9% | 19 | 22 | 0,98 | 1,18 | 2,71 | fora |
| `dariusg` | 78,5% | 27 | 33 | 0,55 | 0,62 | 4,86 | fora |

Os PGM (`ket`, `ddp3`: estado de 8,9 MB) e a Taito F3 (`dariusg`: estado de 4,5 MB, refazer um quadro custa ~4x o
de um Neo Geo) são deterministas, mas precisam de otimização no rollback antes de entrar. O `dariusg` só é determinista
com o `patches/0015` (antes falhava no quadro 139: a tela invertida e o banco de sprites da Taito F3 eram escritos ao
desenhar e ficavam fora do save state).

Os testes com o parceiro em 127.x escutam só no loopback (sem o alerta do firewall do Windows) e abrem com `-window`.

### Rollback mais leve (2026-12-01)

Mudanças que valem para todo jogo:

- Guardar e carregar o estado copia só a janela que a emulação lê dos buffers de saída dos streams de som,
  `[m_sync_position - m_history, m_write_position)`. O buffer inteiro fica fora do CRC. O ICS2115 da PGM roda a até
  ~1 MHz e o buffer guarda ~1 s: eram 8,4 MB copiados a cada quadro. O evento `state_items` (no começo da partida e
  do SyncTest) mostra o que mais pesa no estado.
- No quadro refeito, o vídeo da PGM (`igs023_video`) só ajusta a rolagem do fundo, e a Taito F3 só roda o
  `get_sprite_info`. Ninguém vê o quadro refeito, e nenhuma das duas pinta a tela (`patches/0018`).
- O ESP da F3 (ES5510) roda o programa de cada amostra numa chamada só (`patches/0020`), ~10% mais leve.

Duas tentativas o SyncTest reprovou e ficaram de fora:

- Pular o desenho inteiro da PGM: a rolagem do fundo é gravada no tilemap ao desenhar.
- Tirar o ESP da F3 do rollback: o processador de som lê o ESP, e o tempo do 68000 divergia.

Diagnóstico: com a variável de ambiente `SHMUPX_PROFILE`, o motor imprime no fim uma linha `SHMUPX_PROFILE` com o
tempo de cada CPU, do som de cada dispositivo e do desenho de cada tela (`patches/0019`). Exemplo:
`SHMUPX_PROFILE=1 shmupx-engine dariusg -bench 60`. O resumo da dupla traz `dsp_ms_per_frame` (ESP).

Certificação no Actions com o motor novo (run 46754222215). Os 13 jogos passaram no SyncTest e ficaram com 0 desync.

| Jogo | Antes: acima de um quadro / p95 | Depois: acima de um quadro / p95 |
|---|---|---|
| `ket` | 19,9% / 19 ms | 0,5% / 13 ms |
| `ddp3` | 8,1% / 18 ms | 0,2% / 13 ms |
| `dariusg` | 78,5% / 27 ms | 13,1% / 20 ms |
| `batsugun` (base) | 0,1% / 12 ms | 0,1% / 13 ms |
| `bgaregga` (base) | 0,0% / 7 ms | 0,2% / 12 ms |

As máquinas do Actions variam: há EPYC 7763, 9V74 e 9V45 e Xeon 8573C, e o 7763 é ~30% mais lento. Na mesma rodada,
os PGM empatam com as bases já liberadas, que passam do limite de p95 de 10 ms nessas máquinas. Com isso, `ket` e
`ddp3` passam. O `dariusg` ainda reprova: refazer um quadro custa ~3,5 ms (68000 de som ~1,3, ESP ~1,4, 68EC020
~1,0, medidos num i7 com `SHMUPX_PROFILE`).

### Darius Gaiden mais leve (2026-12-02)

O perfilador por amostragem (o `shmupx-engine.exe` traz a tabela de símbolos) mostrou onde o quadro do `dariusg` pesa:
o ESP era ~25% do tempo, o 68000 de som ~15%, o 68EC020 ~13%, o desenho ~15% (fora do quadro refeito). Mudanças, todas
com o mesmo resultado da emulação original:

- `patches/0021`: o programa do ESP (89 instruções por amostra no Darius Gaiden, um reverb) roda em `run_program`, ~1,6x
  mais rápido que o `execute_run`. O teste `tools/es5510` compara o estado completo do ESP com o do código do upstream.
- `patches/0022`: o 68000 parado no STOP gasta de uma vez o resto da fatia de tempo (o núcleo refazia o STOP a cada 4
  ciclos; o 68000 de som da F3 passa ~20% do tempo assim). Vale para todo jogo com 68000.
- O primeiro quadro refeito de um rollback não guarda de novo o estado que acabou de carregar (o SyncTest já refaz assim).

Certificação no Actions (run 46799876067, motor 9519ddb): os 13 jogos passaram no SyncTest e ficaram com 0 desync.

| Jogo | Antes: acima de um quadro / p95 | Depois: acima de um quadro / p95 | Refazer um quadro |
|---|---|---|---|
| `dariusg` | 5,2% e 13,1% / 18 e 20 ms | 1,2% e 0,7% / 13 e 14 ms | 3,55 → 2,67 ms |
| `batsugun` (base, mesma rodada) | | 0,3% e 0,6% / 13 e 15 ms | 2,71 ms |

Segunda rodada (run 46804399871, o mesmo motor): o `dariusg` caiu numa máquina mais lenta (refazer um quadro 3,57 ms) e
deu 8,9% e 6,5% / 19 e 18 ms, enquanto o `batsugun` caiu numa rápida (2,25 ms, 0,1% e 0,0%). Com a variação das máquinas
do Actions (~30%), o `dariusg` só passa nas rápidas: ainda falta deixar o quadro refeito ~25% mais leve para ele passar
com folga em qualquer uma.

As duas rodadas acima usaram o primeiro `0022`, que pulava o STOP uma instrução antes e não emulava igual ao original
(achado com `tools/igualdade`); a velocidade era quase a mesma. Com o `0022` certo e o primeiro `0021` (run 46821861566):
`dariusg` 3,2% e 4,8% / 16 e 17 ms, refazer um quadro 3,05 ms; `batsugun` 0,1% e 0,0%, 1,72 ms. Com o `run_dariusg` e o
`0023` (motor 9331ecb, run 46875835849) o `dariusg` reprovou de novo, junto com `bgaregga`, `batsugun`, `ket` e `ddp3`,
que já estavam liberados: a rodada caiu em máquinas lentas.

### Darius Gaiden: laço de espera e tilemaps (2026-12-02)

Medido num motor Linux compilado no Ryzen 7 7840HS (mesma fonte e patches, só os drivers do teste), com o teste entre
dois motores (rede `40,10,2`, 3 a 4 minutos):

| Motor | Refazer um quadro | p95 (anfitrião / convidado) | Acima de um quadro |
|---|---|---|---|
| 9331ecb | 1,53 a 1,55 ms | 8 / 9 ms | 0% |
| + `0024` e `0025` | 1,33 a 1,37 ms | 7 / 8 ms | 0% |
| + `0026` | 1,26 a 1,28 ms | 6 / 8 ms | 0% |

- `patches/0024`: 58% das instruções do 68EC020 eram o laço de espera do jogo, que só gira o gerador aleatório até a
  interrupção. O núcleo adianta as voltas inteiras que cabem na fatia de tempo, com o mesmo resultado. O 68EC020 caiu de
  0,47 para 0,26 ms por quadro.
- `patches/0026`: cada rollback fazia o quadro seguinte desenhar de novo todos os tilemaps (~1,4 ms, ~7% da CPU da
  partida, fora do tempo medido do rollback). Agora só o tile que mudou é desenhado. Imagens idênticas às de antes
  (`VOLTAR=1 tools/igualdade/comparar.sh`).
- Conferido contra o motor da main (a943f06): save state igual no quadro 3600, registradores das duas CPUs iguais a cada
  quadro por 10.800 quadros jogando por script, SyncTest ok e 0 desync.

Um lado da dupla fica um quadro mais fundo que o outro (rollbacks de 4 quadros contra 3), e troca de uma partida para a
outra. Com o quadro refeito a ~3 ms (motor instrumentado, parecido com as máquinas lentas do Actions) o lado de 4 quadros
deu 8% acima de um quadro e p95 de 18 ms, e o de 3 quadros 0,15% e 13 ms: é a diferença entre passar e reprovar.

O que sobra no quadro refeito: 68000 de som ~30%, ESP ~19%, 68EC020 ~17%, ES5505 ~9%, guardar o estado ~10%. Medido e
deixado de fora: build com PGO (−8%, dobra o tempo do build e precisa rodar os jogos no Actions), leitura de memória
do 68000 sem chamada virtual (~3%) e log de desfazer da DRAM do ESP (~4%, mexe na troca de estado da dupla).

### O que era o desync do Batsugun e do Grind Stormer

O estado inicial era guardado com eventos ainda pendentes nas filas das linhas de entrada (o RESET do
V25 e o IRQ 4 do 68000, postos no reset da máquina). O carregamento apagava o timer que esvazia a fila
e o evento ficava preso: a linha só funcionava quando a fila enchia (32 eventos). Como a fila não entra
no save state, cada rollback mudava a contagem, e o V25 saía do reset em momentos diferentes nos dois
PCs (quadro 151 no Batsugun, entre o 181 e o 210 no Grind Stormer). O SyncTest não pegava porque não
guardava e carregava o estado inicial como a partida.

A queda do anfitrião (ACCESS VIOLATION) vinha daí: solto do reset na hora errada, o V25 rodava código
inválido, passava do fim da fatia de tempo e adiantava os canais de som; o misturador lia antes do
começo do buffer. Com a linha de RESET certa isso não acontece; o reamostrador também ficou protegido.
