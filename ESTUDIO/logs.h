#ifndef LOGS_H
#define LOGS_H

#define LOG_FILENAME "sistema.log"

#define MAX_USUARIO_LOG 50
#define MAX_ACAO_LOG    100
#define TAMANHO_DATA    11   
#define TAMANHO_HORA    6   

// Tipos de ação
#define ACAO_AGENDAR   1
#define ACAO_EDITAR    2
#define ACAO_ELIMINAR  3
#define ACAO_BUSCAR    4
#define LOGIN          5
#define CADASTRO       6

typedef struct {
    int id;
    char data[TAMANHO_DATA];
    char hora[TAMANHO_HORA];
    char usuario[MAX_USUARIO_LOG];
    char acao[MAX_ACAO_LOG];
} Log;

void registrarLog(const char *usuario, const char *acao);
void listarLogs(void);

#endif