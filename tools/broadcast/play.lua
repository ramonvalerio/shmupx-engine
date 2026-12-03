-- Scripted ranked-like run for tools/broadcast/guard.py (loaded with -autoboot_script). The game starts
-- from its ranked start state (-state shmupx_ranked); the inputs are the same on every run.
--   FRAMES       frames to play, then quit (default 36000, 10 minutes at 60 Hz)
--   SAVE_EVERY   save a state every N frames (0 = never), named f<frame>
--   TIMES        file to write each frame's wall time to, in microseconds (one per line)
--   SEED         input pattern (default 12345)
local frames = tonumber(os.getenv("FRAMES") or "36000")
local save_every = tonumber(os.getenv("SAVE_EVERY") or "0")
local times_path = os.getenv("TIMES")
local seed = tonumber(os.getenv("SEED") or "12345")

local fields = {}
for _, port in pairs(manager.machine.ioport.ports) do
  for name, field in pairs(port.fields) do fields[name] = field end
end
local function set(name, value) if fields[name] then fields[name]:set_value(value) end end
local directions = { "P1 Up", "P1 Down", "P1 Left", "P1 Right" }
local function random() seed = (seed * 1103515245 + 12345) % 2147483648; return seed end

local ticks_per_us = emu.osd_ticks_per_second() / 1e6
local times = {}
for i = 1, frames do times[i] = 0 end
local last_ticks = nil
local n = 0

emu.register_frame_done(function()
  n = n + 1
  local now = emu.osd_ticks()
  if last_ticks then times[n] = (now - last_ticks) / ticks_per_us end
  last_ticks = now

  -- start from the start screen, then play; a coin and start every minute keep the run going
  local phase = n % 3600
  set("Coin 1", (phase >= 3000 and phase < 3006) and 1 or 0)
  set("1 Player Start", ((n >= 30 and n < 36) or (phase >= 3100 and phase < 3106)) and 1 or 0)
  if n % 8 == 0 then
    local r = random()
    for i, d in ipairs(directions) do
      set(d, (math.floor(r / 2 ^ i) % 2 == 1 and math.floor(r / 2 ^ (i + 8)) % 2 == 1) and 1 or 0)
    end
    set("P1 Button 1", math.floor(r / 2 ^ 16) % 4 ~= 0 and 1 or 0)
    set("P1 Button 2", math.floor(r / 2 ^ 20) % 16 == 0 and 1 or 0)
  end

  if save_every > 0 and n % save_every == 0 then manager.machine:save(string.format("f%06d", n)) end
  if n == frames + 1 then
    if times_path then
      local f = io.open(times_path, "w")
      for i = 2, frames do f:write(string.format("%.1f\n", times[i])) end
      f:close()
    end
    manager.machine:exit()
  end
end)
