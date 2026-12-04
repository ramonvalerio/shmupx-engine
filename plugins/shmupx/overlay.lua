-- license:GPL-2.0-or-later
-- ShmupX in-game overlay: what the ShmupX Client shows and changes over a running game. Drawn on
-- MAME's interface layer, like the Caravan counter, so no window sits on top of the game. Nothing
-- here reads or writes emulated memory.
--
--   F1                     SHMUPX {"ev":"open_settings"}: the Client opens controls and monitor
--   viewers<TAB>n          how many people are watching this ranked match (eye icon, bottom center)
--   controls<TAB>TYPE=codes<TAB>...<TAB>chat=codes<TAB>voice=codes
--                          new bindings; codes are MAME tokens separated by "|", a controller code
--                          followed by "@<device id>". An empty list unbinds.
--   SHMUPX {"ev":"display","text":"window|\\.\DISPLAY2"}  screen mode ("window", "fullscreen") or
--                                              monitor of the game changed
--   display<TAB>monitor=\\.\DISPLAY2<TAB>mode=window|fullscreen
--
-- Online co-op chat: Space (or the chat button) opens it, Enter sends, Esc cancels. While it is open
-- the keyboard stays out of the game and of the engine's own shortcuts; the controller keeps playing.
--
--   SHMUPX {"ev":"chat","text":"..."}          the player sent a message
--   SHMUPX {"ev":"voice"}                      the player pressed the voice message button
--   chat<TAB>own|partner<TAB>name<TAB>text     a message to show
--   chat_voice<TAB>seconds                     the microphone is open for this long (0: closed)
--   chat_note<TAB>text                         a short notice in the chat area
--   chat_labels<TAB>hint<TAB>listening         player-facing texts, in the Client's language;
--                                              "{s}" in listening is the seconds left
return function(path, emit)
	local MESSAGE_SECONDS, NOTE_SECONDS = 10, 5
	local MAX_VISIBLE, MAX_KEPT, MAX_CHARS = 3, 20, 120
	local WHITE, OWN, PARTNER, MUTED = 0xffffffff, 0xff57fcff, 0xffffd24a, 0xffb8c0c6
	local PANEL, INPUT_PANEL = 0xb0000000, 0xe60b0d10
	local MARGIN, CHAT_WIDTH, MAX_LINES = 0.015, 0.72, 3
	local SETTINGS_KEY = 'KEYCODE_F1'
	local CONTROLLER_FALLBACK = 'NONE'

	local overlay = {}

	-- per game
	local silent, netplay = false, false
	local viewers, eye = 0, nil
	-- chat
	local open, closing = false, false
	local buffer = {} -- UTF-8 characters
	local messages = {} -- { text, color, at }
	local note, listening_until = nil, nil
	local hint, listening_label = 'Enter: send   Esc: cancel', 'Listening... {s}'
	-- buttons: sequence and whether it was down on the last update
	local buttons = { chat = { seq = nil, down = false }, voice = { seq = nil, down = false } }
	local settings_down = false

	local function now()
		return emu.osd_ticks() / emu.osd_ticks_per_second()
	end

	-- key codes by token, parsed once: F1 is checked on every frame
	local codes = {}

	local function key_down(token)
		local input = manager.machine.input
		local code = codes[token]
		if not code then
			code = input:code_from_token(token)
			codes[token] = code
		end
		return input:code_pressed(code)
	end

	local function set_keyboard(enabled)
		local class = manager.machine.input.device_classes['keyboard']
		if class then class.enabled = enabled end
	end

	local function free_eye()
		if eye and eye.tex then pcall(function () eye.tex:free() end) end
		eye = nil
	end

	local function load_eye()
		local file = io.open(path .. '/overlay/eye.png', 'rb')
		if not file then return nil end
		local data = file:read('a')
		file:close()
		local ok, bitmap = pcall(emu.bitmap_argb32.load, data)
		if not ok then return nil end
		return { tex = manager.machine.render:texture_alloc(bitmap), bitmap = bitmap, w = bitmap.width, h = bitmap.height }
	end

	-- controls

	-- "JOYCODE_1_BUTTON3@<id>": the number of the controller with that id in this process
	local function resolve_code(entry)
		local code, device = entry:match('^([^@]+)@(.+)$')
		if not code then return entry end
		local joysticks = manager.machine.input.device_classes['joystick']
		local product = device:match('product_%S+') or device
		for _, dev in pairs(joysticks and joysticks.devices or {}) do
			if dev.id == device or dev.id:find(product, 1, true) then
				return (code:gsub('^JOYCODE_%d+_', 'JOYCODE_' .. (dev.devindex + 1) .. '_'))
			end
		end
		return code
	end

	local function sequence_of(list)
		local codes = {}
		for entry in list:gmatch('[^|]+') do codes[#codes + 1] = resolve_code(entry) end
		if #codes == 0 then return CONTROLLER_FALLBACK end
		return table.concat(codes, ' OR ')
	end

	function overlay.set_controls(fields)
		for _, field in ipairs(fields) do
			local name, list = field:match('^([%w_]+)=(.*)$')
			if name then
				local tokens = sequence_of(list)
				local button = buttons[name]
				if button then
					button.seq = tokens ~= 'NONE' and manager.machine.input:seq_from_tokens(tokens) or nil
					button.down = true -- a button held while it is bound only counts after a release
				elseif emu.shmupx_set_input_default and not emu.shmupx_set_input_default(name, tokens) then
					emu.print_error('shmupx: control not applied: ' .. name .. ' = ' .. tokens)
				end
			end
		end
	end

	function overlay.set_display(fields)
		local monitor, mode = '', nil
		for _, field in ipairs(fields) do
			local key, value = field:match('^([^=]+)=(.*)$')
			if key == 'monitor' then monitor = value
			elseif key == 'mode' then mode = value end
		end
		if emu.shmupx_set_display and (mode == 'window' or mode == 'fullscreen') then
			emu.shmupx_set_display(monitor, mode == 'fullscreen')
		end
	end

	function overlay.set_viewers(count)
		viewers = math.max(0, math.tointeger(tonumber(count)) or 0)
	end

	-- chat

	local function add_message(text, color)
		messages[#messages + 1] = { text = text, color = color, at = now() }
		while #messages > MAX_KEPT do table.remove(messages, 1) end
	end

	function overlay.chat_message(side, name, text)
		if not netplay or not text then return end
		add_message(name .. ': ' .. text, side == 'own' and OWN or PARTNER)
	end

	function overlay.chat_voice(seconds)
		local n = tonumber(seconds) or 0
		listening_until = n > 0 and now() + n or nil
	end

	function overlay.chat_note(text)
		if text then note = { text = text, at = now() } end
	end

	function overlay.chat_labels(new_hint, new_listening)
		hint = new_hint or hint
		listening_label = new_listening or listening_label
	end

	local function open_chat()
		open, closing, buffer = true, false, {}
		set_keyboard(false)
	end

	local function close_chat()
		open, closing, buffer = false, true, {}
	end

	-- the keyboard comes back once Enter and Esc are up, so closing the chat never reaches the
	-- engine's shortcuts (Esc quits the game)
	local function restore_keyboard()
		set_keyboard(true)
		if key_down('KEYCODE_ENTER') or key_down('KEYCODE_ENTER_PAD') or key_down('KEYCODE_ESC') then
			set_keyboard(false)
		else
			closing = false
		end
	end

	local function submit()
		local text = table.concat(buffer):match('^%s*(.-)%s*$')
		close_chat()
		if text ~= '' then emit({ { 'ev', 'chat' }, { 'text', text } }) end
	end

	local function type_text(typed)
		for _, point in utf8.codes(typed, true) do
			if not open then
				if point == 32 then open_chat() end
			elseif point == 13 then
				submit()
				return
			elseif point == 27 then
				close_chat()
				return
			elseif point == 8 then
				buffer[#buffer] = nil
			elseif point >= 32 and point ~= 127 and #buffer < MAX_CHARS then
				buffer[#buffer + 1] = utf8.char(point)
			end
		end
	end

	local function pressed(button)
		local down = button.seq ~= nil and manager.machine.input:seq_pressed(button.seq)
		local edge = down and not button.down
		button.down = down
		return edge
	end

	-- emu.register_periodic: also runs with the game paused
	function overlay.update()
		local typed = emu.shmupx_typed_text and emu.shmupx_typed_text() or ''
		if silent then return end
		local shown = emu.shmupx_shown_display and emu.shmupx_shown_display() or ''
		if shown ~= '' then emit({ { 'ev', 'display' }, { 'text', shown } }) end
		if closing then restore_keyboard() end
		local settings = key_down(SETTINGS_KEY)
		if settings and not settings_down then emit({ { 'ev', 'open_settings' } }) end
		settings_down = settings
		if not netplay then return end
		if typed ~= '' and not closing and utf8.len(typed) then type_text(typed) end
		if pressed(buttons.chat) then
			if open then close_chat() else open_chat() end
		end
		if pressed(buttons.voice) and not listening_until then emit({ { 'ev', 'voice' } }) end
		if listening_until and now() >= listening_until then listening_until = nil end
	end

	-- drawing

	local function last_lines(lines, count)
		while #lines > count do table.remove(lines, 1) end
		return lines
	end

	-- words of `text` in lines no wider than `width` (fraction of the window)
	local function wrap(text, width)
		local ui = manager.ui
		local lines, line = {}, ''
		for word in text:gmatch('%S+') do
			local candidate = line == '' and word or line .. ' ' .. word
			if ui:get_string_width(candidate) <= width then
				line = candidate
			else
				if line ~= '' then lines[#lines + 1] = line end
				line = ''
				-- a word wider than the line breaks between characters
				for _, point in utf8.codes(word, true) do
					local char = utf8.char(point)
					if line ~= '' and ui:get_string_width(line .. char) > width then
						lines[#lines + 1] = line
						line = ''
					end
					line = line .. char
				end
			end
		end
		if line ~= '' then lines[#lines + 1] = line end
		return lines
	end

	-- a block of lines ending at `bottom`; returns its top
	local function draw_block(container, lines, bottom, color, panel)
		local ui = manager.ui
		local height = ui.line_height
		local width = 0
		for _, line in ipairs(lines) do width = math.max(width, ui:get_string_width(line)) end
		local top = bottom - height * #lines
		container:draw_box(MARGIN * 0.5, top, MARGIN * 1.5 + width, bottom, 0x00000000, panel)
		for i, line in ipairs(lines) do
			container:draw_text(MARGIN, top + height * (i - 1), line, color, 0x00000000)
		end
		return top
	end

	-- a message wrapped once per window shape, not on every frame
	local function message_lines(message, shape)
		if message.shape ~= shape then
			message.shape, message.lines = shape, last_lines(wrap(message.text, CHAT_WIDTH), MAX_LINES)
		end
		return message.lines
	end

	local function draw_chat(container, shape)
		local time = now()
		local gap = manager.ui.line_height * 0.25
		local bottom = 1 - MARGIN
		if open then
			local typed = '> ' .. table.concat(buffer) .. (math.floor(time * 2) % 2 == 0 and '_' or ' ')
			bottom = draw_block(container, wrap(hint, CHAT_WIDTH), bottom, MUTED, INPUT_PANEL)
			bottom = draw_block(container, last_lines(wrap(typed, CHAT_WIDTH), MAX_LINES), bottom, WHITE, INPUT_PANEL) - gap
		end
		if listening_until then
			local text = listening_label:gsub('{s}', tostring(math.max(0, math.ceil(listening_until - time))))
			bottom = draw_block(container, wrap(text, CHAT_WIDTH), bottom, 0xffff4a52, INPUT_PANEL) - gap
		end
		if note and time - note.at < NOTE_SECONDS then
			bottom = draw_block(container, wrap(note.text, CHAT_WIDTH), bottom, MUTED, PANEL) - gap
		end
		-- open: the last messages, however old; closed: only the recent ones
		local shown = 0
		for i = #messages, 1, -1 do
			local message = messages[i]
			if shown >= MAX_VISIBLE or (not open and time - message.at >= MESSAGE_SECONDS) then break end
			bottom = draw_block(container, message_lines(message, shape), bottom, message.color, PANEL) - gap
			shown = shown + 1
		end
	end

	local function draw_viewers(container, target_width, target_height)
		eye = eye or load_eye()
		local ui = manager.ui
		local count = tostring(viewers)
		local height = ui.line_height
		local icon_height = height * 0.72
		local icon_width = eye and icon_height * target_height * eye.w / eye.h / target_width or 0
		local pad = height * 0.3
		local pad_x = pad * target_height / target_width
		local width = icon_width + pad_x + ui:get_string_width(count)
		local left, top = 0.5 - width / 2, 1 - MARGIN * 0.5 - height
		container:draw_box(left - pad_x, top, left + width + pad_x, top + height, 0x00000000, PANEL)
		if eye then
			local icon_top = top + (height - icon_height) / 2
			container:draw_quad(eye.tex, left, icon_top, left + icon_width, icon_top + icon_height, WHITE)
		end
		container:draw_text(left + icon_width + pad_x, top, count, WHITE, 0x00000000)
	end

	-- emu.register_frame_done
	function overlay.draw()
		if silent then return end
		local target = manager.machine.render.ui_target
		if target.width <= 0 or target.height <= 0 then return end
		local container = manager.machine.render.ui_container
		if viewers > 0 then draw_viewers(container, target.width, target.height) end
		if netplay then draw_chat(container, target.width * 100000 + target.height) end
	end

	-- a game started (also after a switch in the same window); `watching`: a broadcast being watched
	function overlay.reset(watching)
		local entry = manager.options.entries['shmupx_netplay']
		silent = watching
		netplay = entry ~= nil and entry:value() ~= ''
		viewers = 0
		open, closing, buffer, messages, note, listening_until = false, false, {}, {}, nil, nil
		settings_down = true
		if emu.shmupx_typed_text then emu.shmupx_typed_text() end
	end

	-- the game closed: the texture belongs to the machine that is leaving
	function overlay.stop()
		if open or closing then set_keyboard(true) end
		open, closing, viewers = false, false, 0
		free_eye()
	end

	return overlay
end
