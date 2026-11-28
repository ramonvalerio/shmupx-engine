-- Estado inicial ranked do DoDonPachi com "C BUTTON FULL-AUTO" (roteiro.lua): entra na tela de serviço
-- (segura o Service Mode, o F2), CONFIGURATION, item 3 (C BUTTON NOT USE) e A para FULL-AUTO, segura o
-- Service Mode para sair (o jogo reinicia e mostra "C BUTTON:FULL-AUTO" no título), 1 ficha e salva
-- states/ddonpach/shmupx_ranked.sta na tela PRESS 1P OR 2P START BUTTON (CREDIT 1).
--   PASSOS=tools/mapping/games/ddonpach-estado.lua shmupx-engine ddonpach -rompath <roms> -video none \
--     -skip_gameinfo -nvram_directory <vazia> -cfg_directory <vazia> -state_directory states \
--     -autoboot_script tools/mapping/roteiro.lua
return {
	entradas = {
		{ 2000, "Service Mode", 240 },   -- tela de serviço (cursor em INPUT CHECK)
		{ 2400, "P1 Down" },             -- CONFIGURATION
		{ 2460, "P1 Button 1" },         -- entra
		{ 2560, "P1 Down" }, { 2600, "P1 Down" }, -- item 3: C BUTTON NOT USE
		{ 2660, "P1 Button 1" },         -- C BUTTON FULL-AUTO
		{ 2760, "Service Mode", 240 },   -- sai; o jogo reinicia
		{ 6000, "Coin 1" },              -- 1 ficha no título
	},
	prints = {},
	salvar = 6240,                       -- tela PRESS START com CREDIT 1
	fim = 6250,
}
