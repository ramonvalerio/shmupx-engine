# Gera a versão especializada do run_program do ES5510 para um programa conhecido do ESP.
#   python gerar_programa.py <arquivo com o run_program> <instr.bin> <nome> <saida.inc>
# O corpo do laço do run_program é repetido uma vez por instrução do programa (até o END), com a instrução e os
# campos decodificados como constantes: o compilador elimina os desvios que dependem só da instrução. O resultado
# é o mesmo do run_program (e do execute_run), conferido pelo tools/es5510.
import struct, sys

fonte, binario, nome, saida = sys.argv[1:5]
s = open(fonte, encoding='utf-8').read().replace('\r\n', '\n')
s = s[s.index('void es5510_device::run_program()'):]
s = s[:s.index('\n}\n') + 3]
ws = struct.unpack('<160Q', open(binario, 'rb').read())
fim = next(i for i, w in enumerate(ws) if (w >> 12) & 0xf == 0xf)

# tabelas do es5510.cpp
RAM = [('RAM_CYCLE_READ', 'RAM_CONTROL_DELAY'), ('RAM_CYCLE_WRITE', 'RAM_CONTROL_DELAY'),
       ('RAM_CYCLE_READ', 'RAM_CONTROL_TABLE_A'), ('RAM_CYCLE_WRITE', 'RAM_CONTROL_TABLE_A'),
       ('RAM_CYCLE_READ', 'RAM_CONTROL_TABLE_B'), ('RAM_CYCLE_DUMP_FIFO', 'RAM_CONTROL_DELAY'),
       ('RAM_CYCLE_READ', 'RAM_CONTROL_IO'), ('RAM_CYCLE_WRITE', 'RAM_CONTROL_IO')]
R, D, B = 1, 2, 3
NOME_SD = {1: 'SRC_DST_REG', 2: 'SRC_DST_DELAY', 3: 'SRC_DST_BOTH'}
SEL = [(R, R, R, R), (R, R, R, D), (R, R, R, B), (R, R, D, R), (R, R, D, B), (R, D, R, R), (R, D, D, R), (R, B, R, R),
       (R, B, D, R), (D, R, R, R), (D, R, R, D), (D, R, R, B), (D, R, D, R), (D, R, D, B), (D, B, R, R), (D, B, D, R)]
OPERANDOS = [2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 0]

def campos(w):
    ciclo, acesso = RAM[(w >> 3) & 7]
    alu_src, alu_dst, mac_src, mac_dst = SEL[(w >> 8) & 0xf]
    op = (w >> 12) & 0xf
    a, b, c, d = (w >> 16) & 0xff, (w >> 24) & 0xff, (w >> 32) & 0xff, (w >> 40) & 0xff
    especial = lambda r: 234 <= r <= 251
    return {
        'cycle': ciclo, 'access': acesso, 'io': 'true' if acesso == 'RAM_CONTROL_IO' else 'false',
        'mac_src': NOME_SD[mac_src], 'mac_dst': NOME_SD[mac_dst], 'alu_src': NOME_SD[alu_src], 'alu_dst': NOME_SD[alu_dst],
        'skippable': 'true' if (w >> 7) & 1 else 'false', 'accumulate': 'true' if (w >> 6) & 1 else 'false',
        'one_operand': 'true' if OPERANDOS[op] == 1 else 'false',
        'op': op, 'aReg': a, 'bReg': b, 'cReg': c, 'dReg': d,
        'mul_idx': c if (mac_dst & R) and c < 0xc0 else 256, 'alu_idx': a if (alu_dst & R) and a < 0xc0 else 256,
        'mul_special': 'true' if (mac_dst & R) and especial(c) else 'false',
        'alu_special': 'true' if (alu_dst & R) and especial(a) else 'false',
    }

ORDEM = ['cycle', 'access', 'io', 'mac_src', 'mac_dst', 'alu_src', 'alu_dst', 'skippable', 'accumulate', 'one_operand',
         'op', 'aReg', 'bReg', 'cReg', 'dReg', 'mul_idx', 'alu_idx', 'mul_special', 'alu_special']
TIPOS = {'cycle': 'ram_cycle_t', 'access': 'ram_control_access_t', 'io': 'bool', 'mac_src': 'op_src_dst_t',
         'mac_dst': 'op_src_dst_t', 'alu_src': 'op_src_dst_t', 'alu_dst': 'op_src_dst_t', 'skippable': 'bool',
         'accumulate': 'bool', 'one_operand': 'bool', 'op': 'uint8_t', 'aReg': 'uint8_t', 'bReg': 'uint8_t',
         'cReg': 'uint8_t', 'dReg': 'uint8_t', 'mul_idx': 'uint16_t', 'alu_idx': 'uint16_t', 'mul_special': 'bool',
         'alu_special': 'bool'}

inicio = s.index('\tdecoded_t beyond;\n\tbool ended = false;\n')
laco = '\twhile (!ended) {\n'
i = s.index(laco, inicio)
corpo_ini = i + len(laco)
fecha = s.index('\n\t}\n', corpo_ini)
corpo = s[corpo_ini:fecha + 1]
cabeca = s[:inicio]
cauda = s[fecha + len('\n\t}\n'):]

velho_decode = """		uint64_t const in = ins[pc_];
		decoded_t &k = pc_ < std::size(decoded) ? decoded[pc_] : beyond;
		if (k.raw != in)
			decode(k, in);
"""
assert corpo.count(velho_decode) == 1
assert cabeca.count('\tuint8_t pc_ = pc;\n') == 1
cabeca = cabeca.replace('void es5510_device::run_program()', f'bool es5510_device::run_{nome}()')
cabeca = cabeca.replace('\tuint8_t pc_ = pc;\n', '\tuint8_t pc_ = 0;\n')
cabeca = cabeca.replace('{\n', '{\n' + f"""	// só o programa conhecido, a partir do começo (o run_once sempre começa do 0)
	if (pc != 0 || std::memcmp(instr.get(), s_programa_{nome}, sizeof(s_programa_{nome})) != 0)
		return false;

""", 1)
assert cauda.rstrip().endswith('}')
cauda = cauda.rstrip()[:-1] + '\treturn true;\n}\n'

partes = []
for pc in range(fim + 1):
    k = campos(ws[pc])
    valores = ', '.join(f'{k[c]}' for c in ORDEM)
    b = corpo.replace(velho_decode, f'		static constexpr known_t k{{ {valores} }};\n')
    b = b.replace('rf[pc_]', f'rf[{pc}]')
    partes.append(f'	// instrução {pc:02x}: {ws[pc]:012x}\n	{{\n{b}	}}\n')

tipo = '\n'.join(f'		{TIPOS[c]} {c};' for c in ORDEM)
programa = ',\n'.join('\t' + ', '.join(f'0x{w:012x}ULL' for w in ws[j:min(j + 4, fim + 1)]) for j in range(0, fim + 1, 4))
texto = f"""// ShmupX: gerado por tools/es5510/gerar_programa.py, não editar à mão.
// Programa do ESP "{nome}" ({fim + 1} instruções até o END): run_program com cada instrução já resolvida.

static const uint64_t s_programa_{nome}[{fim + 1}] = {{
{programa}
}};

{cabeca}	bool ended = false;
	struct known_t {{
{tipo}
	}};

{''.join(partes)}
	(void)ended;
{cauda}"""
open(saida, 'w', encoding='utf-8', newline='\n').write(texto)
print('instruções', fim + 1, 'linhas', texto.count('\n'))
