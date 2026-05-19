#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "menu.h"
#include "clientes.h"
#include "agendamentos.h"
#include "usuarios.h"
#include "logs.h"

void menuPrincipal(Cliente *clientes, int *totalClientes,
                   Agendamento *agendamentos, int *totalAgendamentos,
                   Usuario *usuarios, int *totalUsuarios) {

    int opcao;

    do {
        printf("-------BEM VINDO AO NOSSO ESTÚDIO DE TATUAGEM-------\n");
        printf(" ------ MENU PRINCIPAL ------\n");
        printf("1. Clientes\n");
        printf("2. Agendamentos\n");
        printf("3. Usuarios\n");
        printf("4. Visualizar Logs (admin)\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                menuClientes(clientes, totalClientes);
                break;
            case 2:
                menuAgendamentos(agendamentos, totalAgendamentos);
                break;
            case 3:
                menuUsuarios(usuarios, totalUsuarios);
                break;
            case 4:
                listarLogs();
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);
}

void menuClientes(Cliente *clientes, int *totalClientes) {
    int opcao;

    do {
        printf(" ------ MENU CLIENTES ------\n");
        printf("1. Cadastrar cliente\n");
        printf("2. Listar clientes\n");
        printf("3. Buscar cliente\n");
        printf("4. Atualizar cliente\n");
        printf("5. Deletar cliente\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarCliente(clientes, totalClientes, "admin");   // passa ponteiro
                break;
            case 2:
                listarClientes(clientes, *totalClientes, "admin");    // passa valor
                break;
            case 3:
                buscarCliente(clientes, *totalClientes, "admin");
                break;
            case 4:
                atualizarCliente(clientes, *totalClientes, "admin");
                break;
            case 5:
                deletarCliente(clientes, totalClientes, "admin");     // passa ponteiro
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);
}

void menuAgendamentos(Agendamento *agendamentos, int *totalAgendamentos) {
    (void)agendamentos;         
    (void)totalAgendamentos;  
    int opcao;
    do {
        printf(" ------ MENU AGENDAMENTOS ------\n");
        printf("1. Cadastrar agendamento\n");
        printf("2. Listar agendamentos\n");
        printf("3. Buscar agendamento\n");
        printf("4. Atualizar agendamento\n");
        printf("5. Deletar agendamento\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarAgendamento("admin");
                break;
            case 2:
                listarAgendamentos("admin");
                break;
            case 3:
                buscarAgendamento("admin");
                break;
            case 4:
                atualizarAgendamento("admin");
                break;
            case 5:
                deletarAgendamento("admin");
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
                break;
        }
    } while (opcao != 0);
}

void menuUsuarios(Usuario *usuarios, int *totalUsuarios) {
    int opcao;
    do {
        printf(" ------ MENU USUARIOS ------\n");
        printf("1. Cadastrar usuario\n");
        printf("2. Listar usuarios\n");
        printf("3. Buscar usuario\n");
        printf("4. Deletar usuario\n");
        printf("5. Atualizar usuario\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrarUsuario(usuarios, totalUsuarios, "admin");
                break;
            case 2:
                listarUsuarios(usuarios, *totalUsuarios, "admin");
                break;
            case 3:
                buscarUsuarios(usuarios, *totalUsuarios, "admin");
                break;
            case 4:
                deletarUsuario(usuarios, totalUsuarios, "admin");
                break;
            case 5:
                atualizarUsuario(usuarios, *totalUsuarios, "admin");
                break;
            case 0:
                printf("Saindo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}