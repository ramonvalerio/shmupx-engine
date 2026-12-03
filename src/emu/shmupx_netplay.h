// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_netplay.h

    ShmupX Engine: dupla online com rollback (treino em dupla) e o teste de
    determinismo (SyncTest) que certifica cada jogo.

    O laço principal da máquina passa a ser da dupla: a cada quadro ela lê o
    controle local, troca as entradas com o parceiro, prevê as que ainda não
    chegaram e, quando uma previsão erra, volta ao estado salvo daquele
    quadro e refaz os quadros seguintes sem vídeo nem som.

***************************************************************************/

#ifndef MAME_EMU_SHMUPX_NETPLAY_H
#define MAME_EMU_SHMUPX_NETPLAY_H

#pragma once

#include <cstdint>

class running_machine;
class ioport_field;

namespace shmupx_netplay {

// começo e fim do laço principal da máquina
void start(running_machine &machine);
void stop(running_machine &machine);

// a dupla (ou o SyncTest) comanda o laço principal
bool active();
// um passo do laço principal no lugar do timeslice: um quadro, uma espera ou um rollback
void run_iteration(running_machine &machine);

// o quadro em execução está sendo refeito pelo rollback: sem vídeo, som, espera nem plugins
bool resimulating();
// diagnóstico: tempo gasto pelos DSPs de som (ticks do OSD), no resumo da dupla
void count_dsp_ticks(int64_t ticks);

// diagnóstico (variável de ambiente SHMUPX_PROFILE): tempo de cada CPU emulada, impresso no fim
bool profiling();
void profile_add(const void *device, int64_t ticks);
int64_t profile_ticks();

// mede o tempo de um trecho (som de um dispositivo, desenho de uma tela) com SHMUPX_PROFILE
class profile_scope
{
public:
	profile_scope(const void *device) : m_device(profiling() ? device : nullptr), m_started(m_device ? profile_ticks() : 0) { }
	~profile_scope() { if (m_device) profile_add(m_device, profile_ticks() - m_started); }
private:
	const void *m_device;
	int64_t m_started;
};
// fim do quadro (video_manager::frame_update)
void frame_done();
// tempo esperado de propósito pela sincronia (ticks do OSD) que o throttle não deve compensar
int64_t take_forgiven_ticks();
// time another ShmupX mode waited on purpose (the match broadcast viewer buffering), not to be made up by the throttle
void forgive_ticks(int64_t ticks);

// os controles dos dois jogadores vêm da dupla: true = a dupla decide o campo (estado em state)
bool field_state(const ioport_field &field, bool &state);

} // namespace shmupx_netplay

#endif // MAME_EMU_SHMUPX_NETPLAY_H
