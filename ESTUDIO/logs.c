#include "logs.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

void registrarLog(const char *usuario, const char *acao) {
    FILE *file = fopen("logs.txt", "a");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo de logs\n");
        return;
    }

    Log log;
    time_t agora = time(NULL);
    struct tm *tm_info = localtime(&agora);

    
    log.id = (int)agora;

    strftime(log.data, sizeof(log.data), "%d/%m/%Y", tm_info);
    strftime(log.hora, sizeof(log.hora), "%H:%M", tm_info);
    strcpy(log.usuario, usuario);
    strcpy(log.acao, acao);


    fprintf(file, "%d;%s;%s;%s;%s\n", log.id, log.data, log.hora, log.usuario, log.acao);
    fclose(file);
}

void listarLogs(void) {
    FILE *file = fopen("logs.txt", "r");
    if (file == NULL) {
        printf("Nenhum log encontrado.\n");
        return;
    }

    Log log;
    char linha[300];
    while (fgets(linha, sizeof(linha), file) != NULL) {
        
        linha[strcspn(linha, "\n")] = '\0';
    
        if (sscanf(linha, "%d;%10[^;];%5[^;];%49[^;];%99[^\n]",
                   &log.id, log.data, log.hora, log.usuario, log.acao) == 5) {
            printf("%d - %s - %s - %s - %s\n", log.id, log.data, log.hora, log.usuario, log.acao);
        } else {
            printf("Linha inválida no arquivo de logs: %s\n", linha);
        }
    }
    fclose(file);
}