# Mapas de memória

Um arquivo por ROM (`<rom>.lua`), devolvendo uma tabela:

```lua
return {
  cpu = ":maincpu",            -- CPU padrão dos campos
  fields = {
    score   = { addr = 0x10a000, type = "bcd32" },
    lives   = { addr = 0x10a010, type = "u8" },
    credits = { addr = 0x10fdb0, type = "bcd8" },
  },
  -- Opcional: game over a partir dos valores do quadro.
  gameover = function(v) return v.lives == 0 and v.credits == 0 end,
}
```

Tipos: `u8`, `s8` (com sinal), `u16`, `u32`, `bcd8`, `bcd16`, `bcd32`. Campos aceitam `cpu`, `space` (padrão `program`),
`scale` e `offset`, e `labels` (nome de cada valor, enviado junto como `label`).

`ship(v)` (opcional) devolve o nome da nave/personagem a partir dos campos (ex.: `"Type-A (Laser)"`): vai ao Client
como o campo `ship` e aparece na coluna NAVE / TIPO do ranking. Para achar os endereços:
`tools/mapping/nave-dump.lua` (uma partida por variante de escolha, comparando a RAM).

`progress(v)` (opcional) devolve a fase em que o jogador está (1 = a primeira); o Client recebe a mais longe
(`stage_reached`) e mostra "Stage N" na coluna PROGRESSO do Hi-Score quando a run não é 1CC.

Campo `bombs` (estoque de bombas): o plugin conta cada queda do estoque sem perda de vida no mesmo quadro
(`bombs_used`). Jogo que repõe o estoque alguns quadros depois da morte: `bomb_refill = { stock = 2, frames = 60 }`
(voltar a `stock` até `frames` quadros depois da morte é reposição, não bomba usada).

`playing(v)` (opcional): a partida está em andamento; quando deixa de valer sem game over, a run termina como `abort`.
`starts(v)` (opcional, padrão `playing`): a run começa. `cleared(v)` (opcional): o jogo foi zerado (fim do 1º loop);
depois disso, sair da partida é o fim normal da run (`gameover` com `cleared`).

`extends = "neogeo"`: usa os campos e a `cpu` de `_neogeo.lua` (os do jogo têm prioridade).

`start_frames` (padrão 10) e `cleared_frames` (padrão 1): quantos quadros seguidos `starts` e `cleared` precisam valer.
