#include "menu.h"
#include "clientes.h"
#include "agendamentos.h"
#include "usuarios.h"

#define MAX 100

int main() {

    Cliente clientes[MAX];
    int totalClientes = 0;


    Agendamento agendamentos[MAX];
    int totalAgendamentos = 0;

   
    Usuario usuarios[MAX];
    int totalUsuarios = 0;
    carregarUsuarios(usuarios, &totalUsuarios);

    
    menuPrincipal(clientes, &totalClientes,
                  agendamentos, &totalAgendamentos,
                  usuarios, &totalUsuarios);
                  
    salvarUsuarios(usuarios, totalUsuarios);
    return 0;
}