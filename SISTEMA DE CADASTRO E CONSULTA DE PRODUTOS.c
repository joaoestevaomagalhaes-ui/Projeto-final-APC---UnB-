#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================================
// SISTEMA DE CADASTRO E CONSULTA DE PRODUTOS
// Projeto Final - Disciplina: APC 
// Autor: João
// ============================================================================

// Estrutura de um produto
struct Produto {
    int id;
    char nome[50];
    float preco;
    int quantidade;
};

// Vetor de produtos
struct Produto estoque[50];
int totalProdutos = 0;

// ============================================================================
// Declaração das Funções
// ============================================================================
void telaInicial();
void menuPrincipal();
void cadastrarProduto();
void listarProdutos();
void buscarProduto();
void apagarProduto();
void limparTela();

// ============================================================================
// Função principal
// ============================================================================
int main() {
    telaInicial();
    menuPrincipal();
    return 0;
}

// ============================================================================
// TELA INICIAL 
// ============================================================================
void telaInicial() {
    limparTela();
    printf("=============================================================\n");
    printf("===========  SISTEMA DE CADASTRO DE PRODUTOS  ===============\n");
    printf("=============================================================\n");
    printf("=                                                           =\n");
    printf("=              Bem-vindo ao sistema!                        =\n");
    printf("=              Projeto Final - APC                          =\n");
    printf("=                                                           =\n");
    printf("=============================================================\n");
    printf("\nPressione ENTER para continuar...");
    getchar();
}

// ============================================================================
// MENU PRINCIPAL
// ============================================================================
void menuPrincipal() {
    int opcao;

    do {
        limparTela();
        printf("=============================================================\n");
        printf("                    MENU PRINCIPAL                           \n");
        printf("=============================================================\n");
        printf("1 - Cadastrar produto\n");
        printf("2 - Lista de produtos\n");
        printf("3 - Buscar produto por ID\n");
        printf("4 - Apagar produto\n");
        printf("5 - Sair\n");
        printf("-------------------------------------------------------------\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                cadastrarProduto();
                break;
            case 2:
                listarProdutos();
                break;
            case 3:
                buscarProduto();
                break;
            case 4:
                apagarProduto();
                break;
            case 5:
                printf("\nSaindo...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
                getchar();
        }

    } while (opcao != 5);
}

// ============================================================================
// CADASTRAR PRODUTO
// ============================================================================
void cadastrarProduto() {
    limparTela();

    printf("=============================================================\n");
    printf("                CADASTRAR NOVO PRODUTO                       \n");
    printf("=============================================================\n");

    if (totalProdutos >= 50) {
        printf("Limite de produtos atingido!\n");
        getchar();
        return;
    }

    struct Produto p;

    p.id = totalProdutos + 1;
    printf("ID do produto: %d\n", p.id);

    printf("Nome do produto: ");
    fgets(p.nome, 50, stdin);
    p.nome[strcspn(p.nome, "\n")] = '\0';

    printf("Preco: ");
    scanf("%f", &p.preco);

    printf("Quantidade: ");
    scanf("%d", &p.quantidade);
    getchar();

    estoque[totalProdutos] = p;
    totalProdutos++;

    printf("\nProduto cadastrado com sucesso!\n");
    printf("Pressione ENTER para voltar...");
    getchar();
}

// ============================================================================
// LISTAR PRODUTOS
// ============================================================================
void listarProdutos() {
    limparTela();

    printf("=============================================================\n");
    printf("                     LISTA DE PRODUTOS                       \n");
    printf("=============================================================\n");

    if (totalProdutos == 0) {
        printf("Nenhum produto cadastrado!\n");
    } else {
        for (int i = 0; i < totalProdutos; i++) {
            printf("\nID: %d\n", estoque[i].id);
            printf("Nome: %s\n", estoque[i].nome);
            printf("Preco: R$ %.2f\n", estoque[i].preco);
            printf("Quantidade: %d\n", estoque[i].quantidade);
            printf("-------------------------------------------------------------\n");
        }
    }

    printf("\nPressione ENTER para voltar...");
    getchar();
}

// ============================================================================
// BUSCAR PRODUTO POR ID
// ============================================================================
void buscarProduto() {
    limparTela();

    int id;
    printf("=============================================================\n");
    printf("                     BUSCAR PRODUTO                          \n");
    printf("=============================================================\n");

    if (totalProdutos == 0) {
        printf("Nao ha produtos cadastrados!\n");
        getchar();
        return;
    }

    printf("Digite o ID do produto: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < totalProdutos; i++) {
        if (estoque[i].id == id) {
            printf("\nProduto encontrado!\n");
            printf("ID: %d\n", estoque[i].id);
            printf("Nome: %s\n", estoque[i].nome);
            printf("Preco: R$ %.2f\n", estoque[i].preco);
            printf("Quantidade: %d\n", estoque[i].quantidade);
            printf("\nPressione ENTER para voltar...");
            getchar();
            return;
        }
    }

    printf("\nProduto nao encontrado!\n");
    getchar();
}

// ============================================================================
// APAGAR PRODUTO
// ============================================================================
void apagarProduto() {
    limparTela();

    int id;
    printf("=============================================================\n");
    printf("                    APAGAR PRODUTO                           \n");
    printf("=============================================================\n");

    if (totalProdutos == 0) {
        printf("Nao ha produtos cadastrados!\n");
        getchar();
        return;
    }

    printf("Digite o ID do produto a excluir: ");
    scanf("%d", &id);
    getchar();

    int encontrado = -1;

    for (int i = 0; i < totalProdutos; i++) {
        if (estoque[i].id == id) {
            encontrado = i;
            break;
        }
    }

    if (encontrado == -1) {
        printf("Produto nao encontrado!\n");
        getchar();
        return;
    }

    printf("\nProduto removido!\n");

    for (int i = encontrado; i < totalProdutos - 1; i++) {
        estoque[i] = estoque[i + 1];
        estoque[i].id = i + 1;
    }

    totalProdutos--;

    printf("Pressione ENTER para voltar...");
    getchar();
}

// ============================================================================
// Função para limpar a tela (Windows e Linux)
// ============================================================================
void limparTela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
