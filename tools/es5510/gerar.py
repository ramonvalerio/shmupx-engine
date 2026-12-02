# Gera comparar.cpp: o execute_run do ES5510 do upstream e o run_program do ShmupX lado a lado, fora do MAME.
#   python gerar.py <es5510.cpp upstream> <es5510.h upstream> <es5510.cpp com os patches> <es5510.h com os patches>
#                   <es5510_programas.ipp> <saida.cpp>
import re, sys

up_cpp, up_h, novo_cpp, novo_h, programas, saida = sys.argv[1:7]
t = open(up_cpp, encoding='utf-8').read()
hdr = open(up_h, encoding='utf-8').read()
n_cpp = open(novo_cpp, encoding='utf-8').read()
n_h = open(novo_h, encoding='utf-8').read()

def entre(texto, inicio, fim):
    i = texto.index(inicio)
    return texto[i:texto.index(fim, i)]

helpers = entre(t, 'constexpr uint8_t FLAG_N', 'es5510_device::es5510_device(')
tabelas = entre(t, 'const alu_op_t es5510_device::ALU_OPS', 'static inline char * DESCRIBE_SRC_DST')
tabelas += entre(t, 'const es5510_device::ram_control_t es5510_device::RAM_CONTROL', 'static inline char * DESCRIBE_RAM')
execute_run = entre(t, 'void es5510_device::execute_run()', 'std::unique_ptr<util::disasm_interface> es5510_device::create_disassembler')
resto = t[t.index('#if VERBOSE_EXEC\n#define RETURN_GPR'):]
resto = resto[:resto.index('void es5510_device::run_once()')] + resto[resto.index('int8_t countLowOnes'):]
run_program = n_cpp[n_cpp.index('// ShmupX: o programa do ESP até o END'):]
run_program = run_program.replace('#include "es5510_programas.ipp"', open(programas, encoding='utf-8').read())
membros = entre(n_h, '\t// ShmupX: instruções já separadas', '\tvoid decode(') + '\tvoid decode(decoded_t &k, uint64_t in);\n'

# membros da classe (sem o que depende do MAME)
classe = hdr[hdr.index('\tenum line_t'):hdr.rindex('};')]
classe = '\n'.join(l for l in classe.split('\n') if not re.search(
    r'virtual|set_HALT|get_HALT|run_once|list_program|_instr\(|_dram\(|ATTR_COLD|protected:|private:|public:|DRAM_SIZE = |DRAM_MASK = ', l))

open(saida, 'w', encoding='utf-8').write(f'''// gerado por tools/es5510/gerar.py
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <random>
#include <type_traits>
using s64 = int64_t;
#define BIT(x, n) (((x) >> (n)) & 1)
namespace util {{ template <typename T, typename U> constexpr std::make_signed_t<T> sext(T value, U width) noexcept
{{ return std::make_signed_t<T>(value << (8 * sizeof(value) - width)) >> (8 * sizeof(value) - width); }} }}
constexpr int64_t mul_32x32(int32_t a, int32_t b) {{ return int64_t(a) * int64_t(b); }}
#define LOG_EXEC(...) do {{ }} while (0)
#define DESCRIBE_INSTR(...) do {{ }} while (0)
#define VERBOSE (0)
#define LOG_EXECUTION (1U << 1)
#define VERBOSE_EXEC 0
#define DOL_ROUND_TOWARDS_ZERO 0
{helpers}
struct es5510_device {{
	static constexpr uint32_t DRAM_SIZE = (1<<20);
	static constexpr uint32_t DRAM_MASK = (DRAM_SIZE-1);
	void execute_run();
	void run_program();
	bool run_dariusg();
{classe}
{membros}
}};
using alu_op_t = es5510_device::alu_op_t;
using op_select_t = es5510_device::op_select_t;
{tabelas}
{execute_run}
{resto}
{run_program}
#include "principal.inc"
''')
