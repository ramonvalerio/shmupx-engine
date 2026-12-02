-- Grava o save state "igual" no quadro $QUADRO e fecha o motor (tools/igualdade/comparar.sh).
local n = 0
local alvo = tonumber(os.getenv("QUADRO") or "3600")
emu.register_frame_done(function()
  n = n + 1
  if n == alvo then manager.machine:save("igual") end
  if n == alvo + 2 then manager.machine:exit() end
end)
