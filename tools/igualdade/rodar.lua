local n = 0
local alvo = tonumber(os.getenv("QUADRO") or "3600")
local voltar = os.getenv("VOLTAR") ~= nil
local jogar = voltar or os.getenv("JOGAR") ~= nil
local reg = os.getenv("REGISTROS") and io.open(os.getenv("REGISTROS"), "w")
local itens = os.getenv("ITENS")

local campos = {}
for _, port in pairs(manager.machine.ioport.ports) do
  for nome, f in pairs(port.fields) do campos[nome] = f end
end
local function set(nome, v) if campos[nome] then campos[nome]:set_value(v) end end
local dirs = { "P1 Up", "P1 Down", "P1 Left", "P1 Right" }
local seed = 12345
local function rnd() seed = (seed * 1103515245 + 12345) % 2147483648; return seed end

local tela
for _, s in pairs(manager.machine.screens) do tela = s break end

local estados = {}
for tag, dev in pairs(manager.machine.devices) do
  if dev.state and dev.state["PC"] then
    local e = {}
    for _, k in ipairs({ "PC", "SP", "D0", "D1", "A0", "SR" }) do e[#e + 1] = dev.state[k] end
    estados[#estados + 1] = { tag, e }
  end
end
table.sort(estados, function(a, b) return a[1] < b[1] end)

local function gravar_itens()
  local nomes = {}
  for tag, dev in pairs(manager.machine.devices) do
    for nome, i in pairs(dev.items) do nomes[i] = tag .. "/" .. nome end
  end
  local f = io.open(itens, "w")
  local pos, i = 0, 0
  while true do
    local it = emu.item(i)
    if it.size == 0 then break end
    f:write(string.format("%x %d %s\n", pos, it.size * it.count, nomes[i] or "?"))
    pos = pos + it.size * it.count
    i = i + 1
  end
  f:close()
end

emu.register_frame_done(function()
  n = n + 1
  if n == 2 and itens then gravar_itens() end
  if jogar then
    local fase = n % 3600
    set("Coin 1", (fase >= 300 and fase < 306) and 1 or 0)
    set("1 Player Start", (fase >= 400 and fase < 406 or fase % 600 == 599) and 1 or 0)
    if n % 8 == 0 then
      local r = rnd()
      for i, d in ipairs(dirs) do set(d, (math.floor(r / 2 ^ i) % 2 == 1 and math.floor(r / 2 ^ (i + 8)) % 2 == 1) and 1 or 0) end
      set("P1 Button 1", math.floor(r / 2 ^ 16) % 4 ~= 0 and 1 or 0)
      set("P1 Button 2", math.floor(r / 2 ^ 20) % 16 == 0 and 1 or 0)
    end
  end
  if voltar then
    local f = n % 120
    if f == 0 then manager.machine:save("volta") end
    if f == 60 and n > 120 then manager.machine:load("volta") end
    if f == 62 or f == 75 or f == 119 then tela:snapshot(string.format("%06d.png", n)) end
  end
  if reg then
    local s = { n }
    for _, c in ipairs(estados) do
      for _, e in ipairs(c[2]) do s[#s + 1] = string.format("%x", e.value) end
    end
    reg:write(table.concat(s, " "), "\n")
  end
  if n == alvo then manager.machine:save("igual") end
  if n == alvo + 2 then if reg then reg:close() end manager.machine:exit() end
end)
