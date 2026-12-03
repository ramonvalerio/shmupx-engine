import bisect, sys, zlib

rom, itens = sys.argv[1], sys.argv[2]
a1, a2, b1, b2 = (zlib.decompress(open(f, 'rb').read()[32:]) for f in sys.argv[3:7])
if len({len(a1), len(a2), len(b1), len(b2)}) != 1:
    print(f'{rom}: DIFERENTE (tamanhos {len(a1)} e {len(b1)})')
    sys.exit()
it = [(int(c[0], 16), c[2].strip()) for c in (l.split(None, 2) for l in open(itens))]
inicio = [x[0] for x in it]
item = lambda o: bisect.bisect_right(inicio, o) - 1
NAO_INICIALIZADOS = ('m_fpr.', 'm_mmu_last_page_entry', 'm_shared_data2', 'm_memcard_data')
NUNCA = bytes.fromhex('00ca9a3b')
BOOL_NAO_INICIALIZADOS = ('esp/0/mac_overflow',)

def timer_parado(i):
    b = it[i][0]
    return it[i][1] == '?' and all(x[b - 4:b] == NUNCA for x in (a1, a2, b1, b2))

dif, ruido, fora = {}, 0, 0
BLOCO = 4096
for ini in range(0, len(a1), BLOCO):
    fim = ini + BLOCO
    if a1[ini:fim] == a2[ini:fim] == b1[ini:fim] == b2[ini:fim]:
        continue
    for o in range(ini, min(fim, len(a1))):
        if a1[o] != a2[o] or b1[o] != b2[o]:
            ruido += 1
        elif a1[o] != b1[o]:
            dif.setdefault(item(o), []).append(o)
def bool_lixo(i):
    o = it[i][0]
    return it[i][1].endswith(BOOL_NAO_INICIALIZADOS) and any(x[o] > 1 for x in (a1, a2, b1, b2))

for i in [i for i in dif if any(x in it[i][1] for x in NAO_INICIALIZADOS) or timer_parado(i) or bool_lixo(i)]:
    fora += len(dif.pop(i))
print(f'{rom}: ' + ('DIFERENTE' if dif else 'igual') + f' ({len(a1)} bytes; {ruido} variam entre execuções; {fora} não inicializados)')
for i, v in dif.items():
    print(f'    {it[i][1]}: {len(v)} bytes a partir de {hex(v[0])}')
