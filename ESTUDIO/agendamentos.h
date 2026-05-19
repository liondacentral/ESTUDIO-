#ifndef AGENDAMENTOS_H
#define AGENDAMENTOS_H

#define MAX_AGENDAMENTOS 100
#define ATIVO 1
#define CONCLUIDO 2
#define CANCELADO 3

typedef struct {
    int id;
    char cliente[50];
    char tatuador[50];
    char data[11];     
    char hora[6];      
    char servico[50];
    char descricao[200];
    float valor;
    int status;     
} Agendamento;


void cadastrarAgendamento(const char *usuario);
void listarAgendamentos(const char *usuario);
void buscarAgendamento(const char *usuario);
void atualizarAgendamento(const char *usuario);
void deletarAgendamento(const char *usuario);

#endif