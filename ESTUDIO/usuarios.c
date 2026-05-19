#include "usuarios.h"
#include <stdio.h>
#include <string.h>
#include "logs.h"

void cadastrarUsuario(Usuario *usuarios, int *total, const char *usuario) {
    if (*total >= MAX_USUARIOS) {
        printf("Limite máximo de usuários atingido!\n");
        return;
    }

    int novoId;
    printf("ID: ");
    scanf("%d", &novoId);

    for (int i = 0; i < *total; i++) {
        if (usuarios[i].id == novoId) {
            printf("ID já cadastrado!\n");
            return;
        }
    }

    Usuario *u = &usuarios[*total];
    u->id = novoId;
    printf("Usuario: ");
    scanf("%49s", u->usuario);
    printf("Senha: ");
    scanf("%49s", u->senha);
    printf("Permissão (1=Admin, 2=Recep, 4=Tatuador, soma para múltiplos): ");
    scanf("%d", &u->permissao);
    (*total)++;
    salvarUsuarios(usuarios, *total);  

    registrarLog(usuario, "Cadastrou usuario");
}

void listarUsuarios(Usuario *usuarios, int total, const char *usuario) {
    for (int i = 0; i < total; i++) {
        printf("Usuario: %s | Senha: %s | ID: %d | Permissão: %d\n",
               usuarios[i].usuario, usuarios[i].senha, usuarios[i].id, usuarios[i].permissao);
    }
    
    registrarLog(usuario, "Listou usuarios");
}

void deletarUsuario(Usuario *usuarios, int *total, const char *usuario) {
    int id;
    printf("ID: ");
    scanf("%d", &id);
    for (int i = 0; i < *total; i++) {
        if (usuarios[i].id == id) {
            for (int j = i; j < *total - 1; j++) {
                usuarios[j] = usuarios[j + 1];
            }
            (*total)--;
            salvarUsuarios(usuarios, *total);
            printf("Usuário removido.\n");
            return;
        }
    }
    printf("ID não encontrado.\n");
    
    registrarLog(usuario, "Tentou deletar usuario inexistente");
}

void buscarUsuarios(Usuario *usuarios, int total,const char *usuario) {
    int id;
    printf("ID: ");
    scanf("%d", &id);
    for (int i = 0; i < total; i++) {
        if (usuarios[i].id == id) {
            printf("Usuario: %s | Senha: %s | ID: %d | Permissão: %d\n",
                   usuarios[i].usuario, usuarios[i].senha, usuarios[i].id, usuarios[i].permissao);
            return;
        }
    }
    printf("ID não encontrado.\n");
    
    registrarLog(usuario, "Tentou buscar usuario inexistente");
}

void salvarUsuarios(Usuario *usuarios, int total) {
    FILE *file = fopen("usuarios.txt", "w");
    if (file == NULL) {
        printf("Erro ao salvar arquivo\n");
        return;
    }
    for (int i = 0; i < total; i++) {
        fprintf(file, "%s %s %d %d\n", usuarios[i].usuario, usuarios[i].senha, usuarios[i].id, usuarios[i].permissao);
    }
    fclose(file);
    
    registrarLog("sistema", "Salvou usuarios");
}

void carregarUsuarios(Usuario *usuarios, int *total) {
    FILE *file = fopen("usuarios.txt", "r");
    if (file == NULL) {
        printf("Arquivo não encontrado. Iniciando com lista vazia.\n");
        *total = 0;
        return;
    }
    *total = 0;
    while (*total < MAX_USUARIOS &&
           fscanf(file, "%49s %49s %d %d",
                  usuarios[*total].usuario,
                  usuarios[*total].senha,
                  &usuarios[*total].id,
                  &usuarios[*total].permissao) == 4) {
        (*total)++;
    }
    fclose(file);
}

void atualizarUsuario(Usuario *usuarios, int total, const char *usuario) {
    int idBusca;
    printf("ID do usuário a atualizar: ");
    scanf("%d", &idBusca);

    for (int i = 0; i < total; i++) {
        if (usuarios[i].id == idBusca) {
            printf("\n--- Editando usuário ID %d ---\n", idBusca);
            printf("Login atual: %s\n", usuarios[i].usuario);
            printf("Novo login: ");
            scanf("%49s", usuarios[i].usuario);

            printf("Nova senha: ");
            scanf("%49s", usuarios[i].senha);

            printf("Permissão atual: %d\n", usuarios[i].permissao);
            printf("Nova permissão (1=Admin, 2=Recepção, 4=Tatuador, soma para múltiplos): ");
            scanf("%d", &usuarios[i].permissao);

            if (usuarios[i].permissao < 1 || usuarios[i].permissao > 7) {
                printf("Permissão inválida! Mantendo a anterior: %d\n", usuarios[i].permissao);
            }

            
            salvarUsuarios(usuarios, total);
            registrarLog(usuario, "Atualizou usuario");
            printf("Usuário atualizado com sucesso!\n");
            return;
        }
    }

    printf("Usuário com ID %d não encontrado.\n", idBusca);
}