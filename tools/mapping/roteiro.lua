-- Roteiro de entradas por quadro: { quadro, campo, duração } e prints nos quadros de SHOTS.
if SHMUPX_R then return end
local passos = dofile(os.getenv("PASSOS"))
local f = {}
for _, p in pairs(manager.machine.ioport.ports) do for name, fld in pairs(p.fields) do f[name] = f[name] or fld end end
for _, s in ipairs(passos.entradas) do
  if not f[s[2]] then error("campo desconhecido: " .. tostring(s[2])) end
end
local prints = passos.prints or {}
local n = 0
SHMUPX_R = emu.add_machine_frame_notifier(function()
  n = n + 1
  for _, s in ipairs(passos.entradas) do
    if n == s[1] then f[s[2]]:set_value(1) elseif n == s[1] + (s[3] or 6) then f[s[2]]:set_value(0) end
  end
  for _, q in ipairs(prints) do if n == q then manager.machine.video:snapshot() end end
  if passos.salvar and n == passos.salvar then manager.machine:save('shmupx_ranked'); manager.machine.video:snapshot() end
  if n == passos.fim then manager.machine:exit() end
end)
