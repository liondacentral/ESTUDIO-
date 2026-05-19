#include "clientes.h"
#include <stdio.h>
#include <string.h>
#include "logs.h"

static void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void cadastrarCliente(Cliente *clientes, int *total, const char *usuario) {
    if (*total >= MAX_CLIENTES) { // defina MAX_CLIENTES
        printf("Limite máximo de clientes atingido.\n");
        return;
    }

    Cliente *c = &clientes[*total];

    printf("Idade: ");
    scanf("%d", &c->idade);

    printf("ID: ");
    scanf("%d", &c->id);

    // Valida ID duplicado
    for (int i = 0; i < *total; i++) {
        if (clientes[i].id == c->id) {
            printf("ID já cadastrado.\n");
            return;
        }
    }

    printf("Status (0=inativo,1=ativo): ");
    scanf("%d", &c->status);
    printf("Sexo (0=masculino,1=feminino): ");
    scanf("%d", &c->sexo);

    limparBuffer();
    printf("Nome: ");
    fgets(c->nome, sizeof(c->nome), stdin);
    c->nome[strcspn(c->nome, "\n")] = '\0';

    printf("Telefone: ");
    scanf("%19s", c->telefone);
    printf("Email: ");
    scanf("%99s", c->email);

    (*total)++;
    registrarLog(usuario, "Cadastrou cliente");
}

void listarClientes(Cliente *clientes, int total, const char *usuario) {
    printf("Listagem de Clientes\n");
    for (int i = 0; i < total; i++) {
        printf("ID: %d | Nome: %s | Idade: %d | Status: %d | Sexo: %d | Tel: %s | Email: %s\n",
               clientes[i].id, clientes[i].nome, clientes[i].idade,
               clientes[i].status, clientes[i].sexo, clientes[i].telefone, clientes[i].email);
    }
    registrarLog(usuario, "Listou clientes");
}

void buscarCliente(Cliente *clientes, int total, const char *usuario) {
    int id;
    printf("ID do cliente: ");
    scanf("%d", &id);
    for (int i = 0; i < total; i++) {
        if (clientes[i].id == id) {
            printf("ID: %d | Nome: %s | Idade: %d | Status: %d | Sexo: %d\n",
                   clientes[i].id, clientes[i].nome, clientes[i].idade,
                   clientes[i].status, clientes[i].sexo);
            registrarLog(usuario, "Buscou cliente");
            return;
        }
    }
    printf("Cliente não encontrado.\n");
}

void atualizarCliente(Cliente *clientes, int total, const char *usuario) {
    int id;
    printf("ID do cliente a atualizar: ");
    scanf("%d", &id);
    for (int i = 0; i < total; i++) {
        if (clientes[i].id == id) {
            printf("Novos dados (deixe vazio para manter):\n");
            printf("Idade (atual %d): ", clientes[i].idade);
            int novaIdade;
            if (scanf("%d", &novaIdade) == 1) clientes[i].idade = novaIdade;

            printf("Status (0/1) (atual %d): ", clientes[i].status);
            int novoStatus;
            if (scanf("%d", &novoStatus) == 1) clientes[i].status = novoStatus;

            printf("Sexo (0/1) (atual %d): ", clientes[i].sexo);
            int novoSexo;
            if (scanf("%d", &novoSexo) == 1) clientes[i].sexo = novoSexo;

            limparBuffer();
            printf("Nome (atual %s): ", clientes[i].nome);
            char novoNome[100];
            if (fgets(novoNome, sizeof(novoNome), stdin) && novoNome[0] != '\n') {
                novoNome[strcspn(novoNome, "\n")] = '\0';
                strcpy(clientes[i].nome, novoNome);
            }

            printf("Telefone (atual %s): ", clientes[i].telefone);
            char novoTelefone[20];
            if (scanf("%19s", novoTelefone) == 1) strcpy(clientes[i].telefone, novoTelefone);

            printf("Email (atual %s): ", clientes[i].email);
            char novoEmail[100];
            if (scanf("%99s", novoEmail) == 1) strcpy(clientes[i].email, novoEmail);

            registrarLog(usuario, "Atualizou cliente");
            return;
        }
    }
    printf("Cliente não encontrado.\n");
}

void deletarCliente(Cliente *clientes, int *total, const char *usuario) {
    int id;
    printf("ID do cliente a deletar: ");
    scanf("%d", &id);
    for (int i = 0; i < *total; i++) {
        if (clientes[i].id == id) {
            for (int j = i; j < *total - 1; j++) {
                clientes[j] = clientes[j + 1];
            }
            (*total)--;
            registrarLog(usuario, "Excluiu cliente");
            printf("Cliente removido.\n");
            return;
        }
    }
    printf("Cliente não encontrado.\n");
}