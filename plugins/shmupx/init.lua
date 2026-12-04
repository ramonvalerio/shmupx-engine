-- license:GPL-2.0-or-later
-- ShmupX: lê da memória do jogo, a cada quadro, os campos do mapa do jogo (plugins/shmupx/maps/<rom>.lua)
-- e manda ao Client só o que mudou, uma linha JSON por evento na saída padrão:
--
--   SHMUPX {"ev":"start","rom":"sonicwi2","map":"ok","frame":0}     jogo carregado
--   SHMUPX {"ev":"run_start","frame":1328}                         partida começou
--   SHMUPX {"ev":"field","name":"score","value":12340,"frame":5120}  campo mudou (só durante a run)
--   SHMUPX {"ev":"cleared","frame":88000}                           o jogo foi zerado (1-ALL)
--   SHMUPX {"ev":"gameover","frame":7566,"speed":100.002,"cleared":false}  fim da run (velocidade média, %)
--   SHMUPX {"ev":"abort","frame":9000,"speed":99.998}              partida sumiu sem game over
--   SHMUPX {"ev":"field","name":"route","value":3,"label":"D","frame":900}   zona nova (a letra da rota)
--   SHMUPX {"ev":"field","name":"bombs_used","value":2,"frame":4000}          bombas usadas até aqui
--   SHMUPX {"ev":"caravan_end","frame":18001,"seconds":300}         tempo do Caravan acabou (fecha o jogo)
--   SHMUPX {"ev":"field","name":"ship","value":0,"label":"Type-A (Laser)","frame":40}  nave/personagem escolhida
--   SHMUPX {"ev":"result","title":"tempo_esgotado","survival_ms":300000}  resultado na tela (Caravan: tempo vivido)
--
-- Nave: o mapa pode ter ship(v), que devolve o nome da nave/personagem (e do tipo de tiro) a partir dos
-- campos lidos. Vai ao Client sempre que muda durante a run (a escolha da nave pode estar dentro dela);
-- o último nome é o da partida.
--
-- Fase: o mapa pode ter progress(v), a fase em que o jogador está (1 = a primeira). O Client recebe a
-- fase mais longe alcançada na run (campo stage_reached, só sobe): a coluna PROGRESSO do Hi-Score.
--
-- Caravan (SHMUPX_CARAVAN_SEGUNDOS): contador regressivo desenhado pelo motor no canto da janela, do
-- início da partida até o tempo do Caravan; no zero, o jogo fecha e o placar feito vale (caravana.lua).
--
-- Zerar: o mapa pode ter cleared(v), verdadeiro quando o jogador chega ao fim do jogo (o final do
-- 1º loop). Fica marcado até o fim da run; depois de zerar, sair da partida (final, ranking, título)
-- é o fim normal da run (gameover com "cleared": true), não abort. Com 0 continues, a run de
-- Hi-Score zerada entra também na tabela 1CC.
--
-- Sem jogo (___empty) e com SHMUPX_CAPTURA=1, só lê os controles para o Client mapear (captura.lua).
--
-- O evento start traz "ranked": true quando o motor roda com -shmupx_ranked (opções travadas) e
-- "start_state": true quando a partida começou do estado do ShmupX (states/<rom>/shmupx_ranked.sta: o
-- jogo na tela de start com 1 crédito; a ficha fica travada).
--
-- Trocar de jogo (comando do Client na entrada padrão, uma linha por comando, campos separados por TAB):
--
--   trocar<TAB>rom=ket<TAB>arg=-rompath<TAB>arg=D:\roms<TAB>padrao=window<TAB>env=SHMUPX_IDIOMA=en
--
-- abre outro jogo neste mesmo processo e na mesma janela (o motor guarda a janela entre um jogo e
-- outro: patch 0013). `padrao`: opções que voltam ao padrão antes; `arg`: os argumentos do jogo novo,
-- como na linha de comando; `env`: as variáveis SHMUPX_* do jogo novo (substituem as do processo).
-- Responde SHMUPX {"ev":"switch","rom":"ket","ok":true}; o jogo atual fecha (stop) e o novo abre
-- (start), como dois processos seguidos. Ou "ok":false com "reason" (o Client então abre outro
-- processo). Não troca na dupla online nem para o ranked com outro plugin rodando.
--
-- On the ranked result screen, SHMUPX {"ev":"insert_coin"} means the player pressed coin and wants
-- another match (caravana.lua). The Client answers with coin_spin (the coin spins over the result
-- while the credit is spent) and then trocar, or with message<TAB><text>, a line shown over the game
-- (for example, no credits left).
--
-- Sair (comando do Client na entrada padrão): `sair` fecha o jogo como o X da janela (o motor sai
-- normalmente e o fim da partida é registrado). Serve quando não há janela no PC: na TV pelo MiSTer
-- (-video mister) o motor não abre janela, e o PARAR JOGO do Client não tinha onde clicar.
-- A leitura fica numa thread do Lua, parada na entrada padrão: nada custa ao jogo. Sem entrada (um
-- Client antigo, um atalho), a thread termina na hora.
--
-- Overlay (overlay.lua): controls, monitor, spectator count and online co-op chat over the game.
--
-- Custo por quadro: algumas leituras de memória e comparações, sem alocação quando nada muda.
local exports = {
	name = 'shmupx',
	version = '0.1.0',
	description = 'ShmupX telemetry',
	license = 'GPL-2.0-or-later',
	author = { name = 'ShmupX' } }

local shmupx = exports

local frame_subscription, reset_subscription, stop_subscription, capture_subscription
local caravana
local overlay

-- Variáveis SHMUPX_* do jogo: as do processo ou, depois de uma troca de jogo, as do comando.
local env_override = nil
local function env(name)
	if env_override then return env_override[name] end
	return os.getenv(name)
end

function shmupx.set_folder(path)
	shmupx.path = path
end

-- Watching a broadcast match (-shmupx_broadcast_in): nothing is reported, since it is not the viewer's run.
local silent = false

local function emit(fields)
	if silent then return end
	local parts = {}
	for _, kv in ipairs(fields) do
		local k, v = kv[1], kv[2]
		if v ~= nil then
			if type(v) == 'string' then
				v = '"' .. v:gsub('\\', '\\\\'):gsub('"', '\\"'):gsub('%c', function (c)
					return string.format('\\u%04x', c:byte())
				end) .. '"'
			elseif type(v) == 'boolean' then
				v = v and 'true' or 'false'
			elseif math.type(v) == 'float' then
				v = (v == v and v ~= math.huge and v ~= -math.huge) and string.format('%.3f', v) or 'null'
			else
				v = tostring(v)
			end
			parts[#parts + 1] = '"' .. k .. '":' .. v
		end
	end
	io.stdout:write('SHMUPX {' .. table.concat(parts, ',') .. '}\n')
	io.stdout:flush()
end

-- Leitores por tipo: inteiros na ordem da CPU (o MAME já cuida do endian) e BCD (placar de arcade).
local function bcd(value, digits)
	local out, mult = 0, 1
	for _ = 1, digits do
		out = out + (value & 0xf) * mult
		value = value >> 4
		mult = mult * 10
	end
	return out
end

local readers = {
	u8 = function(space, addr) return space:read_u8(addr) end,
	s8 = function(space, addr) local v = space:read_u8(addr); return v >= 128 and v - 256 or v end,
	u16 = function(space, addr) return space:read_u16(addr) end,
	u32 = function(space, addr) return space:read_u32(addr) end,
	bcd8 = function(space, addr) return bcd(space:read_u8(addr), 2) end,
	bcd16 = function(space, addr) return bcd(space:read_u16(addr), 4) end,
	bcd32 = function(space, addr) return bcd(space:read_u32(addr), 8) end,
}

local function load_map(rom)
	local file = shmupx.path .. '/maps/' .. rom .. '.lua'
	local exists = io.open(file, 'r')
	if not exists then return nil end
	exists:close()
	local chunk, err = loadfile(file)
	if not chunk then
		emu.print_error('shmupx: mapa inválido para ' .. rom .. ': ' .. tostring(err))
		return nil
	end
	local ok, map = pcall(chunk)
	if not ok or type(map) ~= 'table' then
		emu.print_error('shmupx: mapa inválido para ' .. rom)
		return nil
	end
	-- extends = 'neogeo': campos comuns da placa (maps/_neogeo.lua); os do jogo têm prioridade.
	if map.extends then
		local base = load_map('_' .. map.extends)
		if base then
			for name, f in pairs(base.fields or {}) do
				map.fields = map.fields or {}
				if map.fields[name] == nil then map.fields[name] = f end
			end
			map.cpu = map.cpu or base.cpu
		end
	end
	return map
end

-- Monta a lista de campos já resolvida (espaço de memória e leitor), para o quadro só ler e comparar.
local function prepare(map)
	local fields = {}
	for name, f in pairs(map.fields or {}) do
		local cpu = manager.machine.devices[f.cpu or map.cpu or ':maincpu']
		local space = cpu and cpu.spaces[f.space or 'program']
		local read = readers[f.type or 'u8']
		if space and read then
			fields[#fields + 1] = {
				name = name, space = space, read = read, addr = f.addr, labels = f.labels,
				scale = f.scale or 1, offset = f.offset or 0, last = nil }
		else
			emu.print_error('shmupx: campo ' .. name .. ' sem CPU/espaço/tipo válido')
		end
	end
	return fields
end

-- Opções do jogo novo, como na linha de comando: -nome valor, -nome (liga) e -nonome (desliga).
local function apply_args(entries, args, set)
	local i = 1
	while i <= #args do
		local arg = args[i]
		if arg:sub(1, 1) ~= '-' then return 'argumento inesperado: ' .. arg end
		local name = arg:sub(2)
		local entry = entries[name]
		local negated = (not entry) and name:sub(1, 2) == 'no' and entries[name:sub(3)] or nil
		if entry and type(entry:value()) == 'boolean' then
			set(name, entry, true)
			i = i + 1
		elseif negated and type(negated:value()) == 'boolean' then
			set(name:sub(3), negated, false)
			i = i + 1
		elseif entry then
			local value = args[i + 1]
			if value == nil then return 'opção sem valor: ' .. name end
			local current = entry:value()
			if math.type(current) == 'integer' then
				value = math.tointeger(tonumber(value))
				if value == nil then return 'valor inválido: ' .. name end
			elseif type(current) == 'number' then
				value = tonumber(value)
				if value == nil then return 'valor inválido: ' .. name end
				value = value + 0.0
			end
			set(name, entry, value)
			i = i + 2
		else
			return 'opção desconhecida: ' .. name
		end
	end
	return nil
end

-- trocar: valida, prepara as opções e o ambiente do jogo novo e pede ao motor o jogo novo (o atual
-- fecha e o novo abre na mesma janela).
local function switch_game(fields)
	local rom, args, defaults, environment = nil, {}, {}, {}
	for _, field in ipairs(fields) do
		local key, value = field:match('^([^=]+)=(.*)$')
		if key == 'rom' then rom = value
		elseif key == 'arg' then args[#args + 1] = value
		elseif key == 'padrao' then defaults[#defaults + 1] = value
		elseif key == 'env' then
			local name, v = value:match('^([^=]+)=(.*)$')
			if name then environment[name] = v end
		end
	end
	local saved = {}
	local function set(name, entry, value)
		if saved[name] == nil then saved[name] = { entry = entry, value = entry:value() } end
		entry:value(value)
	end
	local function refuse(reason)
		for _, old in pairs(saved) do pcall(function () old.entry:value(old.value) end) end
		emit({ { 'ev', 'switch' }, { 'rom', rom or '' }, { 'ok', false }, { 'reason', reason } })
	end
	if not rom or not emu.driver_find(rom) then return refuse('jogo desconhecido') end
	local entries = manager.options.entries
	local netplay = entries['shmupx_netplay']
	if netplay and netplay:value() ~= '' then return refuse('dupla online') end
	local ranked = false
	for _, arg in ipairs(args) do
		if arg == '-shmupx_ranked' then ranked = true end
		if arg:sub(1, 15) == '-shmupx_netplay' then return refuse('dupla online') end
	end
	-- Ranked: só o plugin do ShmupX pode estar rodando (os plugins só abrem com o processo).
	if ranked then
		for name, plugin in pairs(manager.plugins) do
			if plugin.start and name ~= 'shmupx' then return refuse('plugin ' .. name) end
		end
	end
	local function apply_all()
		for _, name in ipairs(defaults) do
			local entry = entries[name]
			if entry then
				local ok, err = pcall(function () set(name, entry, entry:default_value()) end)
				if not ok then return 'padrão de ' .. name .. ': ' .. tostring(err) end
			end
		end
		local ok, err = pcall(apply_args, entries, args, set)
		if not ok then return tostring(err) end
		return err
	end
	local err = apply_all()
	if err then return refuse(err) end
	if emu.shmupx_revert_locks then
		emu.shmupx_revert_locks()
		err = apply_all()
		if err then return refuse(err) end
	end
	env_override = environment
	emit({ { 'ev', 'switch' }, { 'rom', rom }, { 'ok', true } })
	emu.start(rom)
end

-- Commands of the in-game overlay (overlay.lua)
local function overlay_command(name, fields)
	if name == 'viewers' then
		overlay.set_viewers(fields[1])
	elseif name == 'controls' then
		overlay.set_controls(fields)
	elseif name == 'display' then
		overlay.set_display(fields)
	elseif name == 'chat' then
		overlay.chat_message(fields[1], fields[2] or '', fields[3])
	elseif name == 'chat_voice' then
		overlay.chat_voice(fields[1])
	elseif name == 'chat_note' then
		overlay.chat_note(fields[1])
	elseif name == 'chat_labels' then
		overlay.chat_labels(fields[1], fields[2])
	end
end

local COMMAND_READER = [[
local line = io.read('l')
if line == nil then return 'SHMUPX_EOF' end
return line
]]

-- Canal de comandos: a thread espera uma linha na entrada padrão; a cada atualização da interface
-- (também com o jogo pausado, como na tela de resultado) vê se chegou uma.
local function start_commands()
	local reader = emu.thread()
	reader:start(COMMAND_READER)
	emu.register_periodic(function ()
		if not reader or reader.busy then return end
		local line = reader.result
		if line == 'SHMUPX_EOF' then reader = nil return end
		if line and line ~= '' then
			local fields = {}
			for field in line:gmatch('[^\t]+') do fields[#fields + 1] = field end
			if fields[1] == 'trocar' then
				table.remove(fields, 1)
				switch_game(fields)
			elseif fields[1] == 'sair' then
				manager.machine:exit()
			elseif fields[1] == 'message' and fields[2] then
				manager.machine:popmessage(fields[2])
			elseif fields[1] == 'coin_spin' and caravana then
				caravana.spin_coin()
			elseif overlay then
				overlay_command(table.remove(fields, 1), fields)
			end
		end
		reader:start(COMMAND_READER)
	end)
end

-- Estado da run: começa quando o mapa diz que a partida começou (starts, ou playing), segue enquanto
-- playing for verdadeiro e termina no game over (gameover) ou
-- quando a partida some sem game over (abort: reset, volta ao título). Fora de uma run (boot, título,
-- demonstração automática) nada é enviado, só lido.
function shmupx.startplugin()
	local fields, starts, playing, gameover, frame, running = nil, nil, nil, nil, 0, false
	local ship, last_ship, progress, stage_reached, cleared, was_cleared
	local bomb_refill
	local is_ranked = false
	-- starts precisa valer por start_frames quadros seguidos (descarta valores de transição de tela)
	local start_frames, start_count = 10, 0
	local cleared_frames, cleared_count = 1, 0
	local values = {} -- reaproveitada a cada quadro

	local function use_map(map)
		fields = map and prepare(map) or nil
		values = {}
		playing = map and map.playing or nil
		starts = map and (map.starts or map.playing) or nil
		start_frames, start_count = map and map.start_frames or 10, 0
		gameover = map and map.gameover or nil
		ship, last_ship = map and map.ship or nil, nil
		bomb_refill = map and map.bomb_refill or nil
		progress, stage_reached = map and map.progress or nil, nil
		cleared, was_cleared = map and map.cleared or nil, false
		cleared_frames, cleared_count = map and map.cleared_frames or 1, 0
		running = false
	end

	-- Velocidade média da run: tempo emulado / tempo real (100 = velocidade original da placa).
	local run_emu, run_ticks = 0, 0
	local function run_speed()
		local real = (emu.osd_ticks() - run_ticks) / emu.osd_ticks_per_second()
		if real <= 0 then return 0.0 end
		return (emu.time() - run_emu) / real * 100.0
	end

	local function end_run(ev, at_frame, cleared_run)
		running = false
		emit({ { 'ev', ev }, { 'frame', at_frame }, { 'speed', run_speed() }, { 'cleared', cleared_run } })
	end

	local function ranked()
		local entry = manager.options.entries['shmupx_ranked']
		return entry ~= nil and entry:value() == true
	end

	local function send_field(name, v, label)
		-- The match broadcast compares this score between the player and each viewer at the same frame
		-- (desync check); on the player it is one stored number.
		if name == 'score' and emu.shmupx_broadcast_score then emu.shmupx_broadcast_score(v) end
		emit({ { 'ev', 'field' }, { 'name', name }, { 'value', v }, { 'label', label }, { 'frame', frame } })
	end

	local lives_lost, prev_lives = nil, nil
	local function track_lives()
		local lives = values.lives
		if lives == nil then return end
		if prev_lives ~= nil and lives < prev_lives then lives_lost = (lives_lost or 0) + (prev_lives - lives) end
		prev_lives = lives
	end

	local function score_of_run()
		for i = 1, #(fields or {}) do
			local f = fields[i]
			if f.name == 'score' then return f.last or values.score end
		end
		return nil
	end

	local function close_run(at_frame)
		if not running then return end
		if was_cleared then end_run('gameover', at_frame, true) else end_run('abort', at_frame) end
	end

	-- Bombs used: a map may have a `bombs` field (the bomb stock). Every drop of the stock without a
	-- lost life in the same frame is a bomb used, since dying may refill the stock. A game that refills
	-- some frames after the death says so in `bomb_refill = { stock = n, frames = n }`: a stock that
	-- goes back to `stock` within `frames` of a death is the refill, not a use.
	local bombs_used, last_bombs, last_lives, died_at = 0, nil, nil, nil
	local function track_bombs()
		local bombs, lives = values.bombs, values.lives
		if bombs == nil then return end
		local lost_life = lives ~= nil and last_lives ~= nil and lives < last_lives
		if lost_life then died_at = frame end
		local refilled = bomb_refill ~= nil and died_at ~= nil and bombs == bomb_refill.stock and frame - died_at <= bomb_refill.frames
		if last_bombs ~= nil and bombs < last_bombs and not lost_life and not refilled then
			bombs_used = bombs_used + (last_bombs - bombs)
			send_field('bombs_used', bombs_used)
		end
		last_bombs, last_lives = bombs, lives
	end

	-- Partida Caravan: contador na tela e fim no tempo do Caravan (nil fora do Caravan). No fim, a
	-- partida acaba na telemetria na hora (com a velocidade até ali), antes da pausa do resultado.
	caravana = dofile(shmupx.path .. '/caravana.lua')(shmupx.path, emit, env, {
		finish = close_run,
		is_ranked = function() return is_ranked end,
		result = function()
			local score = score_of_run()
			local lost = fields and lives_lost or nil
			-- Zerou o jogo na run ranked (sem continue): Hi-Score vale também no 1CC.
			return score, lost, was_cleared
		end,
	})
	if caravana then emu.register_frame_done(caravana.draw) end

	-- what the Client shows and changes over the running game
	overlay = dofile(shmupx.path .. '/overlay.lua')(shmupx.path, emit)
	emu.register_frame_done(overlay.draw)
	emu.register_periodic(overlay.update)

	reset_subscription = emu.add_machine_reset_notifier(function ()
		close_run(frame)
		frame, running, start_count = 0, false, 0
		local rom = emu.romname()
		-- Sem jogo e com SHMUPX_CAPTURA=1: só lê os controles para o Client mapear (captura.lua).
		if rom == '___empty' and env('SHMUPX_CAPTURA') == '1' then
			if not capture_subscription then
				capture_subscription = dofile(shmupx.path .. '/captura.lua')(emit)
			end
			return
		end
		local map = load_map(rom)
		use_map(map)
		is_ranked = ranked()
		local watching = manager.options.entries['shmupx_broadcast_in']
		silent = watching ~= nil and watching:value() ~= ''
		overlay.reset(silent)
		-- Depois de saber se a partida é ranked: as imagens do cartão só carregam no ranked ou no Caravan.
		if caravana then caravana.reset() end
		local state_file = io.open('states/' .. rom .. '/shmupx_ranked.sta', 'rb')
		if state_file then state_file:close() end
		emit({ { 'ev', 'start' }, { 'rom', rom }, { 'map', map and 'ok' or 'missing' }, { 'ranked', is_ranked },
			{ 'start_state', is_ranked and state_file ~= nil }, { 'frame', frame } })
	end)

	frame_subscription = emu.add_machine_frame_notifier(function ()
		if manager.machine.paused then return end
		frame = frame + 1
		if caravana then
			-- Jogo sem mapa de memória: o Caravan conta do primeiro quadro.
			if not fields then caravana.start() end
			caravana.tick(frame)
		end
		if not fields then return end
		for i = 1, #fields do
			local f = fields[i]
			values[f.name] = f.read(f.space, f.addr) * f.scale + f.offset
		end

		if running then
			for i = 1, #fields do
				local f = fields[i]
				local v = values[f.name]
				-- O placar não desce numa run: a queda é o jogo zerando a memória no fim (ex.: Darius
				-- Gaiden ao entrar no final), e o placar da run é o de antes.
				if v ~= f.last and not (f.name == 'score' and f.last and v < f.last) then
					f.last = v
					send_field(f.name, v, f.labels and f.labels[v])
				end
			end
			track_bombs()
			track_lives()
			if ship then
				local name = ship(values)
				if name and name ~= last_ship then
					last_ship = name
					send_field('ship', 0, name)
				end
			end
			if progress then
				local stage = progress(values)
				if stage and stage >= 1 and (stage_reached == nil or stage > stage_reached) then
					stage_reached = stage
					send_field('stage_reached', stage)
				end
			end
			if cleared and not was_cleared then
				cleared_count = cleared(values) and cleared_count + 1 or 0
				if cleared_count >= cleared_frames then
					was_cleared = true
					emit({ { 'ev', 'cleared' }, { 'frame', frame } })
				end
			end
			if (gameover and gameover(values)) or (was_cleared and playing and not playing(values)) then
				end_run('gameover', frame, was_cleared)
				-- Ranked: pausa e mostra o resultado; o jogo só fecha quando o jogador parar.
				if is_ranked and caravana then caravana.show_result('fim_de_jogo') end
			elseif playing and not playing(values) then
				end_run('abort', frame)
			end
		elseif (starts == nil) or starts(values) then
			start_count = start_count + 1
			if start_count < start_frames then return end
			running, start_count, was_cleared, cleared_count = true, 0, false, 0
			run_emu, run_ticks = emu.time(), emu.osd_ticks()
			lives_lost, prev_lives = values.lives ~= nil and 0 or nil, values.lives
			bombs_used, last_bombs, last_lives, died_at = 0, nil, nil, nil
			last_ship, stage_reached = nil, nil
			if values.bombs ~= nil then send_field('bombs_used', 0) end
			emit({ { 'ev', 'run_start' }, { 'frame', frame - start_frames + 1 } })
			if caravana then caravana.start() end
			for i = 1, #fields do
				local f = fields[i]
				f.last = values[f.name]
				send_field(f.name, f.last, f.labels and f.labels[f.last])
			end
		else
			start_count = 0
		end
	end)

	stop_subscription = emu.add_machine_stop_notifier(function ()
		close_run(frame)
		emit({ { 'ev', 'stop' }, { 'frame', frame } })
		-- As imagens eram da máquina que fechou; o próximo jogo (troca) carrega as dele.
		if caravana then caravana.stop() end
		overlay.stop()
		use_map(nil)
	end)

	start_commands()
end

return exports
