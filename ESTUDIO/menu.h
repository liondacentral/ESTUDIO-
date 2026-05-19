#ifndef MENU_H
#define MENU_H

#include "clientes.h"
#include "agendamentos.h"
#include "usuarios.h"
#define MAX_CLIENTES 100
void menuPrincipal(Cliente *clientes, int *totalClientes,
                   Agendamento *agendamentos, int *totalAgendamentos,
                   Usuario *usuarios, int *totalUsuarios);
void menuClientes(Cliente *clientes, int *totalClientes);
void menuAgendamentos(Agendamento *agendamentos, int *totalAgendamentos);
void menuUsuarios(Usuario *usuarios, int *totalUsuarios);

#endif