// ShmupX: gerado por tools/es5510/gerar_programa.py, não editar à mão.
// Programa do ESP "dariusg" (89 instruções até o END): run_program com cada instrução já resolvida.

static const uint64_t s_programa_dariusg[89] = {
	0xffffffff9040ULL, 0xed7def679128ULL, 0xef7beb690168ULL, 0xec7df3690128ULL,
	0xee7bea6b0168ULL, 0x7f69f36b0000ULL, 0xed7cffff9128ULL, 0x7a67ffff9040ULL,
	0x7f6b7a689000ULL, 0xec7c69f19128ULL, 0xee686bf09040ULL, 0x07fff45f9300ULL,
	0x06fff4f39440ULL, 0x055fffff9048ULL, 0x2affffff9300ULL, 0x275f5ff39148ULL,
	0x265fffff9340ULL, 0x2a5affff9128ULL, 0x275f5ff39148ULL, 0x265affff9140ULL,
	0xffffffff9040ULL, 0x07fff45f9308ULL, 0x06fff4f39440ULL, 0x055fffff9048ULL,
	0x2afff4609300ULL, 0x275f5ff39148ULL, 0x2660ffff9148ULL, 0x3364ffff9128ULL,
	0x656effff9168ULL, 0x666cffff9168ULL, 0x08fff35f9448ULL, 0x10ffffff9300ULL,
	0x0b5fffff9040ULL, 0x1bfff4609300ULL, 0x185f5ff39148ULL, 0x1160ffff9148ULL,
	0x0468ffff9128ULL, 0x0364ffff9040ULL, 0x02fff45f9300ULL, 0x0165ffff9040ULL,
	0x435fffff9128ULL, 0x3466ffff9040ULL, 0x07fff45f9300ULL, 0x06fff4f39440ULL,
	0x055fffff9048ULL, 0x2affffff9300ULL, 0x275f5ff39148ULL, 0x265fffff9340ULL,
	0x2a5d213f9128ULL, 0x275f5ff39148ULL, 0x265d21409148ULL, 0x6a5b005c9128ULL,
	0x206df3200128ULL, 0xfffff35c0040ULL, 0x6a205c3e9128ULL, 0x25fff35b1300ULL,
	0x33ff583e5340ULL, 0x30ff3e3d9340ULL, 0x2f6b593d0340ULL, 0x30ff3d3f0300ULL,
	0x25ff3e400340ULL, 0x46ff5c5ec340ULL, 0x2f695e5ed340ULL, 0x5eff5c5ec300ULL,
	0x5e5a5e5ed340ULL, 0x5effffff9300ULL, 0x5e5dffff9340ULL, 0x07fff45f9300ULL,
	0x06fff4f39440ULL, 0x055fffff9048ULL, 0x2afff4609300ULL, 0x275f5ff39148ULL,
	0x2660ffff9148ULL, 0x3361ffff9128ULL, 0x626effff9168ULL, 0x636cffff9168ULL,
	0x08fff35f9448ULL, 0x10ffffff9300ULL, 0x0b5fffff9040ULL, 0x1bfff4609300ULL,
	0x185f5ff39148ULL, 0x1160ffff9148ULL, 0x0467ffff9128ULL, 0x0361ffff9040ULL,
	0x02fff45f9300ULL, 0x0162ffff9040ULL, 0x435fffff9128ULL, 0x3463ffff9040ULL,
	0xfffffffff040ULL
};

bool es5510_device::run_dariusg()
{
	// só o programa conhecido, a partir do começo (o run_once sempre começa do 0)
	if (pc != 0 || std::memcmp(instr.get(), s_programa_dariusg, sizeof(s_programa_dariusg)) != 0)
		return false;

	int32_t *const g = gpr.get();
	int16_t *const d = dram.get();
	const uint64_t *const ins = instr.get();

	uint8_t pc_ = 0;
	ram_t r_n = ram, r_p = ram_p, r_pp = ram_pp;
	int16_t dil_ = dil;
	int64_t machl_ = machl;
	bool ovf = mac_overflow;
	int8_t ccr_ = ccr;
	int8_t cmr_ = cmr;
	int16_t dl[2] = { dol[0], dol[1] };
	int dlc = dol_count;
	int32_t dbase_ = dbase, dlength_ = dlength, minc = memincrement, mmask = memmask;
	int8_t mshift = memshift;
	int32_t abase_ = abase, bbase_ = bbase;
	int mulshift_ = mulshift;
	alu_t a = alu;
	mulacc_t m = mulacc;

	// o banco é o próprio array dos GPR (257 posições; o save state guarda as 0xc0 primeiras): 0xc0..0xff são os
	// registradores especiais já calculados e 256 é o destino de uma escrita sem efeito
	int32_t *const rf = g;
	for (int i = 0xc0; i < 234; i++) rf[i] = 0;
	rf[234] = (ser0r) << 8; rf[235] = (ser0l) << 8; rf[236] = (ser1r) << 8; rf[237] = (ser1l) << 8;
	rf[238] = (ser2r) << 8; rf[239] = (ser2l) << 8; rf[240] = (ser3r) << 8; rf[241] = (ser3l) << 8;
	auto upd_mac = [&] () {
		rf[242] = ovf ? (machl_ < 0 ? 0x00000000 : 0x00ffffff) : (machl_ >>  0) & 0x00ffffff;
		rf[243] = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (machl_ >> 24) & 0x00ffffff;
	};
	upd_mac();
	rf[244] = (dil_) << 8;
	rf[245] = dlength_; rf[246] = abase_; rf[247] = bbase_; rf[248] = dbase_; rf[249] = sigreg;
	rf[250] = ccr_ << 16; rf[251] = cmr_ << 16;
	rf[252] = 0x00ffffff; rf[253] = 0x00800000; rf[254] = 0x007fffff; rf[255] = 0;

	auto rd = [&] (uint8_t reg) -> int32_t { return rf[reg]; };

	// write_reg com o estado local
	auto wr = [&] (uint8_t reg, int32_t value) {
		value &= 0x00ffffff;
		if (reg < 0xc0) {
			rf[reg] = value;
			return;
		}
		switch (reg) {
		case 234: ser0r = (((value) >> 8) & 0xffff); rf[234] = (ser0r) << 8; break;
		case 235: ser0l = (((value) >> 8) & 0xffff); rf[235] = (ser0l) << 8; break;
		case 236: ser1r = (((value) >> 8) & 0xffff); rf[236] = (ser1r) << 8; break;
		case 237: ser1l = (((value) >> 8) & 0xffff); rf[237] = (ser1l) << 8; break;
		case 238: ser2r = (((value) >> 8) & 0xffff); rf[238] = (ser2r) << 8; break;
		case 239: ser2l = (((value) >> 8) & 0xffff); rf[239] = (ser2l) << 8; break;
		case 240: ser3r = (((value) >> 8) & 0xffff); rf[240] = (ser3r) << 8; break;
		case 241: ser3l = (((value) >> 8) & 0xffff); rf[241] = (ser3l) << 8; break;
		case 242: {
			int64_t masked = machl_ & (s64(0x00ffffffU) << 24);
			int64_t shifted = (int64_t)(value & 0x00ffffff) << 0;
			machl_ = util::sext(masked | shifted, 48);
			upd_mac();
			break;
		}
		case 243: {
			int64_t masked = machl_ & (s64(0x00ffffffU) << 0);
			int64_t shifted = (int64_t)(value & 0x00ffffff) << 24;
			machl_ = util::sext(masked | shifted, 48);
			ovf = false;
			upd_mac();
			break;
		}
		case 244: {
			int8_t n = 0;
			for (int32_t x = value; (x & 1) == 1; x >>= 1)
				++n;
			mshift = n;
			memsiz = 0x00ffffff >> (24 - mshift);
			mmask = 0x00ffffff & ~memsiz;
			minc = 1 << mshift;
			dbase_ &= mmask;
			rf[248] = dbase_;
			break;
		}
		case 245: dlength_ = value; rf[245] = value; break;
		case 246: abase_ = value; rf[246] = value; break;
		case 247: bbase_ = value; rf[247] = value; break;
		case 248: dbase_ = value; rf[248] = value; break;
		case 249:
			sigreg = value;
			mulshift_ = BIT(sigreg, 22) ? 1 : 2;
			rf[249] = sigreg;
			break;
		case 250: ccr_ = (value >> 16) & FLAG_MASK; rf[250] = ccr_ << 16; break;
		case 251: cmr_ = (value >> 16) & (FLAG_MASK | FLAG_NOT); rf[251] = cmr_ << 16; break;
		default: break;
		}
	};

	// destino de uma escrita em registrador: GPR, nenhum efeito (DESCARTE) ou especial (wr)
	auto target = [] (uint8_t reg, bool to_reg, uint16_t &idx, bool &special) {
		special = to_reg && reg >= 234 && reg <= 251;
		idx = to_reg && reg < 0xc0 ? reg : 256;
	};
	uint16_t mul_idx, alu_idx;
	bool mul_special, alu_special;
	target(m.cReg, (m.dst & SRC_DST_REG) != 0, mul_idx, mul_special);
	target(a.aReg, (a.dst & SRC_DST_REG) != 0, alu_idx, alu_special);

	// write_to_dol
	auto to_dol = [&] (int32_t value) {
		uint16_t const dol16 = round_24_to_16(value);
		if (dlc >= 2) {
			dl[0] = dl[1];
			dl[1] = dol16;
		} else {
			dl[dlc++] = dol16;
		}
	};

	bool ended = false;
	struct known_t {
		ram_cycle_t cycle;
		ram_control_access_t access;
		bool io;
		op_src_dst_t mac_src;
		op_src_dst_t mac_dst;
		op_src_dst_t alu_src;
		op_src_dst_t alu_dst;
		bool skippable;
		bool accumulate;
		bool one_operand;
		uint8_t op;
		uint8_t aReg;
		uint8_t bReg;
		uint8_t cReg;
		uint8_t dReg;
		uint16_t mul_idx;
		uint16_t alu_idx;
		bool mul_special;
		bool alu_special;
	};

	// instrução 00: ffffffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 255, 255, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[0];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 01: ed7def679128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 103, 239, 125, 237, 256, 103, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[1];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 02: ef7beb690168
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, false, 0, 105, 235, 123, 239, 256, 105, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[2];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 03: ec7df3690128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, false, 0, 105, 243, 125, 236, 256, 105, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[3];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 04: ee7bea6b0168
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, false, 0, 107, 234, 123, 238, 256, 107, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[4];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 05: 7f69f36b0000
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, false, 0, 107, 243, 105, 127, 105, 107, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[5];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 06: ed7cffff9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 124, 237, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[6];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 07: 7a67ffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 103, 122, 103, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[7];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 08: 7f6b7a689000
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 104, 122, 107, 127, 107, 104, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[8];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 09: ec7c69f19128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 241, 105, 124, 236, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[9];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 0a: ee686bf09040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 240, 107, 104, 238, 104, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[10];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 0b: 07fff45f9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 95, 244, 255, 7, 256, 95, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[11];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 0c: 06fff4f39440
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_BOTH, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 244, 255, 6, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[12];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 0d: 055fffff9048
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 95, 5, 95, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[13];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 0e: 2affffff9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 255, 42, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[14];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 0f: 275f5ff39148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 95, 95, 39, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[15];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 10: 265fffff9340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 95, 38, 95, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[16];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 11: 2a5affff9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 90, 42, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[17];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 12: 275f5ff39148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 95, 95, 39, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[18];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 13: 265affff9140
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 90, 38, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[19];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 14: ffffffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 255, 255, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[20];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 15: 07fff45f9308
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 95, 244, 255, 7, 256, 95, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[21];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 16: 06fff4f39440
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_BOTH, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 244, 255, 6, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[22];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 17: 055fffff9048
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 95, 5, 95, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[23];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 18: 2afff4609300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 96, 244, 255, 42, 256, 96, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[24];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 19: 275f5ff39148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 95, 95, 39, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[25];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 1a: 2660ffff9148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 96, 38, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[26];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 1b: 3364ffff9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 100, 51, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[27];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 1c: 656effff9168
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 110, 101, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[28];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 1d: 666cffff9168
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 108, 102, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[29];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 1e: 08fff35f9448
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_BOTH, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 95, 243, 255, 8, 256, 95, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[30];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 1f: 10ffffff9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 255, 16, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[31];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 20: 0b5fffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 95, 11, 95, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[32];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 21: 1bfff4609300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 96, 244, 255, 27, 256, 96, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[33];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 22: 185f5ff39148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 95, 95, 24, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[34];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 23: 1160ffff9148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 96, 17, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[35];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 24: 0468ffff9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 104, 4, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[36];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 25: 0364ffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 100, 3, 100, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[37];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 26: 02fff45f9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 95, 244, 255, 2, 256, 95, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[38];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 27: 0165ffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 101, 1, 101, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[39];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 28: 435fffff9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 95, 67, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[40];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 29: 3466ffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 102, 52, 102, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[41];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 2a: 07fff45f9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 95, 244, 255, 7, 256, 95, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[42];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 2b: 06fff4f39440
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_BOTH, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 244, 255, 6, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[43];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 2c: 055fffff9048
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 95, 5, 95, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[44];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 2d: 2affffff9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 255, 42, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[45];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 2e: 275f5ff39148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 95, 95, 39, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[46];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 2f: 265fffff9340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 95, 38, 95, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[47];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 30: 2a5d213f9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 63, 33, 93, 42, 256, 63, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[48];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 31: 275f5ff39148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 95, 95, 39, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[49];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 32: 265d21409148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 64, 33, 93, 38, 256, 64, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[50];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 33: 6a5b005c9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 92, 0, 91, 106, 256, 92, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[51];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 34: 206df3200128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, false, 0, 32, 243, 109, 32, 256, 32, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[52];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 35: fffff35c0040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, false, 0, 92, 243, 255, 255, 256, 92, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[53];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 36: 6a205c3e9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 62, 92, 32, 106, 256, 62, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[54];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 37: 25fff35b1300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, false, 1, 91, 243, 255, 37, 256, 91, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[55];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 38: 33ff583e5340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, false, 5, 62, 88, 255, 51, 256, 62, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[56];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 39: 30ff3e3d9340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 61, 62, 255, 48, 256, 61, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[57];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 3a: 2f6b593d0340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, false, 0, 61, 89, 107, 47, 107, 61, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[58];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 3b: 30ff3d3f0300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, false, 0, 63, 61, 255, 48, 256, 63, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[59];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 3c: 25ff3e400340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, false, 0, 64, 62, 255, 37, 256, 64, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[60];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 3d: 46ff5c5ec340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 12, 94, 92, 255, 70, 256, 94, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[61];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 3e: 2f695e5ed340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 13, 94, 94, 105, 47, 105, 94, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[62];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 3f: 5eff5c5ec300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 12, 94, 92, 255, 94, 256, 94, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[63];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 40: 5e5a5e5ed340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 13, 94, 94, 90, 94, 90, 94, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[64];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 41: 5effffff9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 255, 94, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[65];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 42: 5e5dffff9340
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 93, 94, 93, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[66];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 43: 07fff45f9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 95, 244, 255, 7, 256, 95, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[67];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 44: 06fff4f39440
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_BOTH, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 244, 255, 6, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[68];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 45: 055fffff9048
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 95, 5, 95, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[69];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 46: 2afff4609300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 96, 244, 255, 42, 256, 96, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[70];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 47: 275f5ff39148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 95, 95, 39, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[71];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 48: 2660ffff9148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 96, 38, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[72];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 49: 3361ffff9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 97, 51, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[73];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 4a: 626effff9168
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 110, 98, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[74];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 4b: 636cffff9168
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 108, 99, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[75];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 4c: 08fff35f9448
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_BOTH, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 95, 243, 255, 8, 256, 95, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[76];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 4d: 10ffffff9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 255, 16, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[77];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 4e: 0b5fffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 95, 11, 95, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[78];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 4f: 1bfff4609300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 96, 244, 255, 27, 256, 96, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[79];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 50: 185f5ff39148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 243, 95, 95, 24, 256, 256, false, true };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[80];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 51: 1160ffff9148
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_WRITE, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 96, 17, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[81];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 52: 0467ffff9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 103, 4, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[82];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 53: 0361ffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 97, 3, 97, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[83];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 54: 02fff45f9300
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 95, 244, 255, 2, 256, 95, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[84];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 55: 0162ffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 98, 1, 98, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[85];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 56: 435fffff9128
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_DUMP_FIFO, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_DELAY, SRC_DST_REG, SRC_DST_REG, false, false, true, 9, 255, 255, 95, 67, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[86];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 57: 3463ffff9040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, true, 9, 255, 255, 99, 52, 99, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[87];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}
	// instrução 58: fffffffff040
	{
		r_pp = r_p;
		r_p = r_n;
		static constexpr known_t k{ RAM_CYCLE_READ, RAM_CONTROL_DELAY, false, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, SRC_DST_REG, false, true, false, 15, 255, 255, 255, 255, 256, 256, false, false };

		// RAM cycle N-2 (leitura): DIL
		if (r_pp.cycle != RAM_CYCLE_WRITE) {
			if (r_pp.io) {
				dil_ = 0;
			} else {
				dil_ = d[r_pp.address & DRAM_MASK];
			}
			rf[244] = (dil_) << 8;
		}

		// início do RAM cycle N
		r_n.cycle = k.cycle;
		r_n.io = k.io;
		int32_t const offset = rf[88];
		switch (k.access) {
		case RAM_CONTROL_DELAY: {
			int32_t const x = dbase_ + offset;
			int32_t const len = dlength_ + minc;
			int32_t r;
			if (x >= 0 && x < len)
				r = x;
			else if (len > 0 && x >= len && x - len < len)
				r = x - len;
			else
				r = x % len;
			r_n.address = (r & mmask) >> mshift;
			break;
		}
		case RAM_CONTROL_TABLE_A:
			r_n.address = ((abase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_TABLE_B:
			r_n.address = ((bbase_ + offset) & mmask) >> mshift;
			break;
		case RAM_CONTROL_IO:
			r_n.address = offset & 0x00fffff0;
			break;
		}
#if defined(__GNUC__)
		if (!r_n.io)
			__builtin_prefetch(&d[r_n.address & DRAM_MASK]);
#endif

		bool const skippable = k.skippable;
		bool skip = false;
		if (skippable) {
			bool sat = (ccr_ & cmr_ & FLAG_MASK) != 0;
			if (isFlagSet(cmr_, FLAG_NOT))
				sat = !sat;
			skip = sat;
		}

		// resultado do multiplicador N-1
		if (m.write_result) {
			m.product = mul_32x32(util::sext(m.cValue, 24), util::sext(m.dValue, 24)) << mulshift_;
			m.result = m.product + (m.accumulate ? machl_ : 0);
			ovf = m.result < -(s64(1) << 47) || m.result >= (s64(1) << 47);
			machl_ = m.result;
			upd_mac();
			int32_t const tmp = ovf ? (machl_ < 0 ? 0x00800000 : 0x007fffff) : (m.result & 0x0000ffffff000000ULL) >> 24;
			rf[mul_idx] = tmp & 0x00ffffff;
			if (mul_special)
				wr(m.cReg, tmp);
			if (m.dst & SRC_DST_DELAY)
				to_dol(tmp);
		}

		// início do multiplicador N
		m.cReg = k.cReg;
		m.dReg = k.dReg;
		m.src = k.mac_src;
		m.dst = k.mac_dst;
		m.accumulate = k.accumulate;
		m.write_result = !skip;
		mul_idx = k.mul_idx;
		mul_special = k.mul_special;
		if (m.src == SRC_DST_REG) {
			m.cValue = rd(m.cReg);
		} else {
			uint32_t const dil24 = dil_ << 8;
			m.cValue = dil24;
		}
		m.dValue = rd(m.dReg);

		// resultado da ALU N-1
		if (a.write_result) {
			uint8_t flags = ccr_;
			// MOV (a maior parte dos programas) não mexe nas flags
			a.result = a.op == 0x9 ? a.bValue : alu_operation(a.op, a.aValue, a.bValue, flags);
			if (a.op != OP_CMP) {
				rf[alu_idx] = a.result & 0x00ffffff;
				if (alu_special)
					wr(a.aReg, a.result);
				if (a.dst & SRC_DST_DELAY)
					to_dol(a.result);
			}
			if (a.update_ccr) {
				ccr_ = flags;
				rf[250] = ccr_ << 16;
			}
		}

		// início da ALU N
		a.aReg = k.aReg;
		a.bReg = k.bReg;
		a.op = k.op;
		a.src = k.alu_src;
		a.dst = k.alu_dst;
		a.write_result = !skip || (a.op == OP_CMP);
		a.update_ccr = !skippable || (a.op == OP_CMP);
		alu_idx = k.alu_idx;
		alu_special = k.alu_special;

		if (a.op == 0xf) {
			// END com o HALT ligado (alu_operation_end): para aqui, sem voltar o PC a 0
			state = STATE_HALTED;
			host_control &= ~0x04;
			dbase_ -= minc;
			if (dbase_ < 0)
				dbase_ = dlength_;
			rf[248] = dbase_;
			ended = true;
		} else if (k.one_operand) {
			if (a.src == SRC_DST_REG) {
				a.bValue = rd(a.bReg);
			} else {
				a.bValue = dil_ << 8;
			}
		} else {
			if (a.src == SRC_DST_REG) {
				a.aValue = rd(a.aReg);
			} else {
				a.aValue = dil_ << 8;
			}
			a.bValue = rd(a.bReg);
		}

		// RAM cycle N-1 (escrita)
		if (r_p.cycle != RAM_CYCLE_READ) {
			if (r_p.cycle == RAM_CYCLE_WRITE && !r_p.io) {
				d[r_p.address & DRAM_MASK] = dl[0];
			}
			dl[0] = dl[1];
			if (dlc > 0)
				--dlc;
		}

		++pc_;
	}

	(void)ended;
	pc = pc_;
	ram = r_n;
	ram_p = r_p;
	ram_pp = r_pp;
	dil = dil_;
	machl = machl_;
	mac_overflow = ovf;
	ccr = ccr_;
	cmr = cmr_;
	dol[0] = dl[0];
	dol[1] = dl[1];
	dol_count = dlc;
	dbase = dbase_;
	dlength = dlength_;
	memincrement = minc;
	memmask = mmask;
	memshift = mshift;
	abase = abase_;
	bbase = bbase_;
	mulshift = mulshift_;
	alu = a;
	mulacc = m;
	icount = 0; // o laço do run_once terminava gastando o resto da fatia parado
	return true;
}
