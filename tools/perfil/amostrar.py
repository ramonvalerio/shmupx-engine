# Perfilador por amostragem do ShmupX Engine no Windows, sem administrador.
#   python amostrar.py <shmupx-engine.exe> <segundos> <saida.txt> -- <argumentos do motor>
# Ex.: python amostrar.py D:\...\shmupx-engine.exe 25 perfil.txt -- dariusg -rompath D:\ShmupXClient\roms
#        -skip_gameinfo -nothrottle -video none -sound none -window -str 60
# Suspende a thread mais ocupada ~2000 vezes por segundo, lê o RIP e soma por função (tabela de símbolos COFF do
# executável; o build não remove os símbolos). Fora do executável, soma pela DLL. Grava também <saida>.pkl com os
# endereços brutos (RVA) para ver instrução por instrução (capstone).
import bisect, collections, os, ctypes, ctypes.wintypes as wt, pickle, struct, subprocess, sys, time

exe, segundos, saida = sys.argv[1], float(sys.argv[2]), sys.argv[3]
args = sys.argv[sys.argv.index('--') + 1:]

raw = open(exe, 'rb').read()
pe = struct.unpack_from('<I', raw, 0x3c)[0]
_, nsec, _, symptr, nsym = struct.unpack_from('<HHIII', raw, pe + 4)
optsz = struct.unpack_from('<H', raw, pe + 20)[0]
secs = [struct.unpack_from('<I', raw, pe + 24 + optsz + 40 * i + 12)[0] for i in range(nsec)]
strtab = symptr + 18 * nsym
syms = []
i = 0
while i < nsym:
    o = symptr + 18 * i
    name = raw[o:o + 8]
    value, secnum, typ, cls, naux = struct.unpack_from('<IhHBB', raw, o + 8)
    if name[:4] == b'\0\0\0\0':
        off = struct.unpack_from('<I', name, 4)[0]
        name = raw[strtab + off:raw.index(b'\0', strtab + off)]
    else:
        name = name.rstrip(b'\0')
    if secnum > 0 and (typ & 0x30) == 0x20:
        syms.append((secs[secnum - 1] + value, name.decode('latin1')))
    i += 1 + naux
syms.sort()
addrs = [a for a, _ in syms]
tamanho_exe = struct.unpack_from('<I', raw, pe + 24 + 56)[0]  # SizeOfImage

def nome(rva):
    k = bisect.bisect_right(addrs, rva) - 1
    return syms[k][1] if k >= 0 else '?'

k32 = ctypes.WinDLL('kernel32', use_last_error=True)
k32.CreateToolhelp32Snapshot.restype = wt.HANDLE
k32.OpenThread.restype = wt.HANDLE
proc = subprocess.Popen([exe] + args, cwd=os.path.dirname(os.path.abspath(exe)), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
time.sleep(4)

class THREADENTRY32(ctypes.Structure):
    _fields_ = [('dwSize', wt.DWORD), ('cntUsage', wt.DWORD), ('th32ThreadID', wt.DWORD), ('th32OwnerProcessID', wt.DWORD),
                ('tpBasePri', wt.LONG), ('tpDeltaPri', wt.LONG), ('dwFlags', wt.DWORD)]
class MODULEENTRY32(ctypes.Structure):
    _fields_ = [('dwSize', wt.DWORD), ('th32ModuleID', wt.DWORD), ('th32ProcessID', wt.DWORD), ('GlblcntUsage', wt.DWORD),
                ('ProccntUsage', wt.DWORD), ('modBaseAddr', ctypes.c_void_p), ('modBaseSize', wt.DWORD), ('hModule', wt.HMODULE),
                ('szModule', ctypes.c_char * 256), ('szExePath', ctypes.c_char * 260)]

snap = k32.CreateToolhelp32Snapshot(0x18, proc.pid)
me = MODULEENTRY32(); me.dwSize = ctypes.sizeof(me)
k32.Module32First(snap, ctypes.byref(me))
base = me.modBaseAddr
mods = []
while True:
    mods.append((me.modBaseAddr, me.modBaseAddr + me.modBaseSize, me.szModule.decode()))
    if not k32.Module32Next(snap, ctypes.byref(me)):
        break
k32.CloseHandle(snap)

def modulo(a):
    for lo, hi, n in mods:
        if lo <= a < hi:
            return n
    return 'desconhecido'

snap = k32.CreateToolhelp32Snapshot(0x4, 0)
te = THREADENTRY32(); te.dwSize = ctypes.sizeof(te)
tids = []
ok = k32.Thread32First(snap, ctypes.byref(te))
while ok:
    if te.th32OwnerProcessID == proc.pid:
        tids.append(te.th32ThreadID)
    ok = k32.Thread32Next(snap, ctypes.byref(te))
k32.CloseHandle(snap)

def cputime(h):
    c, e, kt, ut = (ctypes.c_ulonglong() for _ in range(4))
    k32.GetThreadTimes(h, ctypes.byref(c), ctypes.byref(e), ctypes.byref(kt), ctypes.byref(ut))
    return kt.value + ut.value
hs = {t: k32.OpenThread(0x0002 | 0x0008 | 0x0040, False, t) for t in tids}
t0 = {t: cputime(h) for t, h in hs.items()}
time.sleep(1)
t1 = {t: cputime(h) for t, h in hs.items()}
h = hs[max(hs, key=lambda t: t1[t] - t0[t])]

# CONTEXT x64: 1232 bytes alinhados em 16; ContextFlags em 0x30, Rip em 0xF8
buf = ctypes.create_string_buffer(1232 + 16)
addr = (ctypes.addressof(buf) + 15) & ~15
cont = collections.Counter()
rvas = collections.Counter()
n = 0
fim = time.time() + segundos
while time.time() < fim and proc.poll() is None:
    if k32.SuspendThread(h) == 0xFFFFFFFF:
        break
    ctypes.memmove(addr + 0x30, struct.pack('<I', 0x100001), 4)  # CONTEXT_CONTROL
    if k32.GetThreadContext(h, ctypes.c_void_p(addr)):
        rip = struct.unpack('<Q', ctypes.string_at(addr + 0xF8, 8))[0]
        rva = rip - base
        dentro = 0 <= rva < tamanho_exe
        cont[nome(rva) if dentro else 'fora: ' + modulo(rip)] += 1
        if dentro:
            rvas[rva] += 1
        n += 1
    k32.ResumeThread(h)
    espera = time.perf_counter() + 0.0005  # sleep curto no Windows pode durar 15 ms
    while time.perf_counter() < espera:
        pass
proc.kill()
pickle.dump((rvas, syms), open(saida + '.pkl', 'wb'))
with open(saida, 'w') as f:
    f.write(f'amostras {n}\n')
    for k, v in cont.most_common(80):
        f.write(f'{100 * v / n:6.2f}% {k}\n')
print(open(saida).read()[:4000])
