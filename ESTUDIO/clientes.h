#ifndef CLIENTES_H
#define CLIENTES_H
#define MAX_CLIENTES 100 
typedef struct {
    int idade;
    int id;
    int status;  // 0 = inativo, 1 = ativo
    int sexo;    // 0 = masculino, 1 = feminino
    char nome[100];
    char telefone[20];
    char email[100];
} Cliente;

void cadastrarCliente(Cliente *clientes, int *total, const char *usuario);
void listarClientes(Cliente *clientes, int total, const char *usuario);
void buscarCliente(Cliente *clientes, int total, const char *usuario);
void atualizarCliente(Cliente *clientes, int total, const char *usuario);
void deletarCliente(Cliente *clientes, int *total, const char *usuario);

#endif