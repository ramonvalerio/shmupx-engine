// license:GPL-2.0-or-later
// copyright-holders:ShmupX
/***************************************************************************

    shmupx_netplay.h

    ShmupX Engine: dupla online com rollback (treino em dupla), o teste de
    determinismo (SyncTest) que certifica cada jogo e a transmissão da
    partida para quem assiste (modo telespectador).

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
class ioport_port;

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
// fim do quadro (video_manager::frame_update)
void frame_done();
// tempo esperado de propósito pela sincronia (ticks do OSD) que o throttle não deve compensar
int64_t take_forgiven_ticks();

// os controles dos dois jogadores vêm da dupla: true = a dupla decide o campo (estado em state)
bool field_state(const ioport_field &field, bool &state);

// Transmissão da partida (-shmupx_cast_out quem joga, -shmupx_cast_in quem assiste), no laço
// offline: depois de cada passo do laço principal (fronteira de quadro: quadro-chave, dados de quem
// assiste), a cada porta de entrada travada no quadro (quem joga grava o valor, quem assiste põe o
// gravado) e depois de travar todas
void after_timeslice(running_machine &machine);
void port_latched(ioport_port &port);
void ports_latched();

} // namespace shmupx_netplay

#endif // MAME_EMU_SHMUPX_NETPLAY_H
