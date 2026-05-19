#include "agendamentos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "logs.h"
#include "usuarios.h"



void cadastrarAgendamento(const char *usuario) {
    FILE *file = fopen("agendamentos.txt", "a");
    if (file == NULL) {
        printf("Erro ao abrir arquivo\n");
        return;
    }
    Agendamento agendamento;

    printf("ID: ");
    scanf("%d", &agendamento.id);

    printf("Cliente: ");
    scanf(" %[^\n]", agendamento.cliente);  // permite espaços

    printf("Tatuador: ");
    scanf(" %[^\n]", agendamento.tatuador); // permite espaços

    printf("Data (dd/mm/aaaa): ");
    scanf("%s", agendamento.data);

    printf("Hora (hh:mm): ");
    scanf("%s", agendamento.hora);

    printf("Serviço: ");
    scanf(" %[^\n]", agendamento.servico);

    printf("Descrição: ");
    scanf(" %[^\n]", agendamento.descricao);

    printf("Valor: R$ ");
    scanf("%f", &agendamento.valor);

    printf("\nSTATUS:\n");
    printf("%d - Ativo\n", ATIVO);
    printf("%d - Concluído\n", CONCLUIDO);
    printf("%d - Cancelado\n", CANCELADO);
    printf("Status: ");
    scanf("%d", &agendamento.status);

    if (agendamento.status != ATIVO && 
        agendamento.status != CONCLUIDO && 
        agendamento.status != CANCELADO) {
        printf("Status inválido! Agendamento não salvo.\n");
        fclose(file);
        return;
    }

    fprintf(file, "%d|%s|%s|%s|%s|%s|%s|%.2f|%d\n",
            agendamento.id,
            agendamento.cliente,
            agendamento.tatuador,
            agendamento.data,
            agendamento.hora,
            agendamento.servico,
            agendamento.descricao,
            agendamento.valor,
            agendamento.status);
    fclose(file);

    registrarLog(usuario, "Cadastrou agendamento");
}

void deletarAgendamento(const char *usuario) {
    int idBusca, encontrado = 0;
    printf("ID do agendamento a deletar: ");
    scanf("%d", &idBusca);

    FILE *file = fopen("agendamentos.txt", "r");
    if (file == NULL) {
        printf("Arquivo de agendamentos não encontrado.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL) {
        printf("Erro ao criar arquivo temporário.\n");
        fclose(file);
        return;
    }

    Agendamento a;

    while (fscanf(file, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%f|%d\n",
                  &a.id, a.cliente, a.tatuador, a.data, a.hora,
                  a.servico, a.descricao, &a.valor, &a.status) == 9) {
        if (a.id != idBusca) {
            fprintf(temp, "%d|%s|%s|%s|%s|%s|%s|%.2f|%d\n",
                    a.id, a.cliente, a.tatuador, a.data, a.hora,
                    a.servico, a.descricao, a.valor, a.status);
        } else {
            encontrado = 1;
        }
    }

    fclose(file);
    fclose(temp);

    if (encontrado) {
        remove("agendamentos.txt");
        rename("temp.txt", "agendamentos.txt");
        printf("Agendamento removido com sucesso.\n");
        registrarLog(usuario, "Deletou agendamento");
    } else {
        remove("temp.txt");
        printf("Agendamento com ID %d não encontrado.\n", idBusca);
    }
}



void listarAgendamentos(const char *usuario) {
    FILE *file = fopen("agendamentos.txt", "r");
    if (file == NULL) {
        printf("Nenhum agendamento encontrado.\n");
        return;
    }
    Agendamento a;
    printf("\n--- LISTA DE AGENDAMENTOS ---\n");
    while (fscanf(file, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%f|%d\n",
                  &a.id, a.cliente, a.tatuador, a.data, a.hora,
                  a.servico, a.descricao, &a.valor, &a.status) == 9) {
        printf("ID: %d\n", a.id);
        printf("Cliente: %s\n", a.cliente);
        printf("Tatuador: %s\n", a.tatuador);
        printf("Data: %s | Hora: %s\n", a.data, a.hora);
        printf("Serviço: %s\n", a.servico);
        printf("Descrição: %s\n", a.descricao);
        printf("Valor: R$ %.2f\n", a.valor);
        printf("Status: %d\n\n", a.status);
    }
    fclose(file);
    registrarLog(usuario, "Listou agendamentos");
}



void buscarAgendamento(const char *usuario) {
    int idBusca, encontrado = 0;
    printf("ID do agendamento: ");
    scanf("%d", &idBusca);
    FILE *file = fopen("agendamentos.txt", "r");
    if (file == NULL) {
        printf("Arquivo de agendamentos não existe.\n");
        return;
    }
    Agendamento a;
    while (fscanf(file, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%f|%d\n",
                  &a.id, a.cliente, a.tatuador, a.data, a.hora,
                  a.servico, a.descricao, &a.valor, &a.status) == 9) {
        if (a.id == idBusca) {
            encontrado = 1;
            printf("\n--- AGENDAMENTO ENCONTRADO ---\n");
            printf("ID: %d\n", a.id);
            printf("Cliente: %s\n", a.cliente);
            printf("Tatuador: %s\n", a.tatuador);
            printf("Data: %s | Hora: %s\n", a.data, a.hora);
            printf("Serviço: %s\n", a.servico);
            printf("Descrição: %s\n", a.descricao);
            printf("Valor: R$ %.2f\n", a.valor);
            printf("Status: %d\n", a.status);
            break;
        }
    }
    fclose(file);
    if (!encontrado)
        printf("Agendamento com ID %d não encontrado.\n", idBusca);
    registrarLog(usuario, "Buscou agendamento");
}


void atualizarAgendamento(const char *usuario) {
    int idBusca;
    int encontrado = 0;
    printf("ID do agendamento a atualizar: ");
    scanf("%d", &idBusca);

    FILE *file = fopen("agendamentos.txt", "r");
    if (file == NULL) {
        printf("Arquivo de agendamentos não encontrado.\n");
        return;
    }

    FILE *temp = fopen("temp.txt", "w");
    if (temp == NULL) {
        printf("Erro ao criar arquivo temporário.\n");
        fclose(file);
        return;
    }

    Agendamento a; 


    while (fscanf(file, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%f|%d\n",
                  &a.id, a.cliente, a.tatuador, a.data, a.hora,
                  a.servico, a.descricao, &a.valor, &a.status) == 9) {

        if (a.id == idBusca) {
            encontrado = 1;
            printf("\n--- Editando agendamento ID %d ---\n", a.id);

            printf("Novo Cliente (atual: %s): ", a.cliente);
            scanf(" %[^\n]", a.cliente);

            printf("Novo Tatuador (atual: %s): ", a.tatuador);
            scanf(" %[^\n]", a.tatuador);

            printf("Nova Data (atual: %s): ", a.data);
            scanf("%s", a.data);

            printf("Nova Hora (atual: %s): ", a.hora);
            scanf("%s", a.hora);

            printf("Novo Serviço (atual: %s): ", a.servico);
            scanf(" %[^\n]", a.servico);

            printf("Nova Descrição (atual: %s): ", a.descricao);
            scanf(" %[^\n]", a.descricao);

            printf("Novo Valor (atual: R$ %.2f): R$ ", a.valor);
            scanf("%f", &a.valor);

            printf("\nSTATUS:\n");
            printf("%d - Ativo\n", ATIVO);
            printf("%d - Concluído\n", CONCLUIDO);
            printf("%d - Cancelado\n", CANCELADO);
            printf("Novo status: ");
            scanf("%d", &a.status);

            if (a.status != ATIVO && a.status != CONCLUIDO && a.status != CANCELADO) {
                printf("Status inválido! Operação cancelada.\n");
                fclose(file);
                fclose(temp);
                remove("temp.txt");
                return;
            }
        }

       
        fprintf(temp, "%d|%s|%s|%s|%s|%s|%s|%.2f|%d\n",
                a.id, a.cliente, a.tatuador, a.data, a.hora,
                a.servico, a.descricao, a.valor, a.status);
    }

    fclose(file);
    fclose(temp);

    if (encontrado) {
        remove("agendamentos.txt");
        rename("temp.txt", "agendamentos.txt");
        printf("Agendamento atualizado com sucesso!\n");
        registrarLog(usuario, "Atualizou agendamento");
    } else {
        remove("temp.txt");
        printf("Agendamento com ID %d não encontrado.\n", idBusca);
    }
}
   