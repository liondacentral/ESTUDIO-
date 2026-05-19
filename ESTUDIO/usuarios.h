// usuarios.h
#ifndef USUARIOS_H
#define USUARIOS_H

#define MAX_USUARIOS 100
#define ADMIN       1
#define RECEPCIONISTA 2
#define TATUADOR     4

typedef struct {
    int id;
    int permissao;
    char usuario[100];
    char senha[100];
} Usuario;

void cadastrarUsuario(Usuario *usuarios, int *total, const char *usuario);
void listarUsuarios(Usuario *usuarios, int total, const char *usuario);
void buscarUsuarios(Usuario *usuarios, int total, const char *usuario);
void salvarUsuarios(Usuario *usuarios, int total);               
void carregarUsuarios(Usuario *usuarios, int *total);    
void atualizarUsuario(Usuario *usuarios, int total, const char *usuario);       
void deletarUsuario(Usuario *usuarios, int *total, const char *usuario);

#endif