#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>

#define MAX_PRODUTOS 100
#define NOME_ARQUIVO "produtos.txt"

typedef struct {
    int id;
    char nome[50];
    float preco;
    int quantidade;
} Produto;

Produto lista_produtos[MAX_PRODUTOS];
int total_produtos = 0;

void mostrar_menu();
void carregar_produtos_do_arquivo();
void adicionar_produto();
void buscar_produto_por_codigo();
void imprimir_produtos();
void ordenar_e_imprimir();

void carregar_produtos_do_arquivo() {
    FILE *arquivo;
    arquivo = fopen(NOME_ARQUIVO, "r");

    if (arquivo == NULL) {
        printf("ERRO \n", NOME_ARQUIVO);
        exit(1);
    }

    char linha[256];

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (sscanf(linha, "%d %s %f %d",
                  &lista_produtos[total_produtos].id,
                  lista_produtos[total_produtos].nome,
                  &lista_produtos[total_produtos].preco,
                  &lista_produtos[total_produtos].quantidade) == 4) {

            total_produtos++;
            if (total_produtos >= MAX_PRODUTOS) {
                printf("AVISO: Limite maximo de produtos atingido.\n");
                break;
            }
        }
    }

    fclose(arquivo);
    printf("Carregados %d produtos do arquivo.\n", total_produtos);
}

void imprimir_produtos() {
    printf("\n==== LISTA DE PRODUTOS CADASTRADOS (Total: %d) ====\n", total_produtos);
    printf("-----------------------------------------------------------------\n");
    printf("| ID  | %-20s | %-10s | %-10s |\n", "NOME", "PRECO (R$)", "QUANTIDADE");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < total_produtos; i++) {
        printf("| %-3d | %-20s | R$ %-7.2f | %-10d |\n",
               lista_produtos[i].id,
               lista_produtos[i].nome,
               lista_produtos[i].preco,
               lista_produtos[i].quantidade);
    }
    printf("-----------------------------------------------------------------\n");
}

void buscar_produto_por_codigo() {
    int id_busca;
    printf("\nDigite o ID do produto que deseja buscar: ");
    scanf("%d", &id_busca);

    for (int i = 0; i < total_produtos; i++) {
        if (lista_produtos[i].id == id_busca) {
            printf("\nPRODUTO ENCONTRADO:\n");
            printf("ID: %d\n", lista_produtos[i].id);
            printf("Nome: %s\n", lista_produtos[i].nome);
            printf("Preco: R$ %.2f\n", lista_produtos[i].preco);
            printf("Quantidade em Estoque: %d\n", lista_produtos[i].quantidade);
            return;
        }
    }

    printf("\nProduto com ID %d nao encontrado.\n", id_busca);
}

void adicionar_produto() {
    if (total_produtos >= MAX_PRODUTOS) {
        printf("\nERRO: O estoque esta cheio! Nao e possivel adicionar mais produtos.\n");
        return;
    }

    printf("\n==== ADICIONAR NOVO PRODUTO ====\n");

    int novo_id = (total_produtos > 0) ? lista_produtos[total_produtos - 1].id + 1 : 101;

    printf("ID do novo produto (Automatico: %d)\n", novo_id);
    lista_produtos[total_produtos].id = novo_id;

    printf("Nome do produto: ");
    while (getchar() != '\n');
    fgets(lista_produtos[total_produtos].nome, 50, stdin);
    lista_produtos[total_produtos].nome[strcspn(lista_produtos[total_produtos].nome, "\n")] = 0;

    printf("Preco (R$): ");
    scanf("%f", &lista_produtos[total_produtos].preco);

    printf("Quantidade em Estoque: ");
    scanf("%d", &lista_produtos[total_produtos].quantidade);

    total_produtos++;

    printf("\nProduto '%s' (ID %d) adicionado com sucesso!\n",
           lista_produtos[total_produtos - 1].nome,
           lista_produtos[total_produtos - 1].id);
}

void ordenar_e_imprimir() {
    Produto lista_ordenada[MAX_PRODUTOS];
    memcpy(lista_ordenada, lista_produtos, total_produtos * sizeof(Produto));

    for (int i = 0; i < total_produtos - 1; i++) {
        for (int j = 0; j < total_produtos - i - 1; j++) {
            if (lista_ordenada[j].preco > lista_ordenada[j + 1].preco) {
                Produto temp = lista_ordenada[j];
                lista_ordenada[j] = lista_ordenada[j + 1];
                lista_ordenada[j + 1] = temp;
            }
        }
    }

    printf("\n==== LISTA DE PRODUTOS ORDENADA POR PRECO (Total: %d) ====\n", total_produtos);
    printf("-----------------------------------------------------------------\n");
    printf("| ID  | %-20s | %-10s | %-10s |\n", "NOME", "PRECO (R$)", "QUANTIDADE");
    printf("-----------------------------------------------------------------\n");

    for (int i = 0; i < total_produtos; i++) {
        printf("| %-3d | %-20s | R$ %-7.2f | %-10d |\n",
               lista_ordenada[i].id,
               lista_ordenada[i].nome,
               lista_ordenada[i].preco,
               lista_ordenada[i].quantidade);
    }
    printf("-----------------------------------------------------------------\n");
}

void mostrar_menu() {
    printf("\n==== MENU DE OPCOES ====\n");
    printf("1. Adicionar produto\n");
    printf("2. Buscar produto por codigo\n");
    printf("3. Imprimir produtos\n");
    printf("4. Ordenar por preco e imprimir\n");
    printf("5. Sair\n");
    printf("Escolha uma opcao: ");
}

int main() {
    int opcao;

    // A linha setlocale foi removida para garantir que o código leia o arquivo com ponto decimal (5.49),
    // que é o formato mais universal e que estava no seu arquivo original.
    // setlocale(LC_ALL, "Portuguese"); 
    
    carregar_produtos_do_arquivo();

    do {
        mostrar_menu();
        if (scanf("%d", &opcao) != 1) {
            while(getchar() != '\n');
            opcao = 0;
            printf("\nOpcao invalida. Tente novamente.\n");
            continue;
        }

        switch (opcao) {
            case 1:
                adicionar_produto();
                break;
            case 2:
                buscar_produto_por_codigo();
                break;
            case 3:
                imprimir_produtos();
                break;
            case 4:
                ordenar_e_imprimir();
                break;
            case 5:
                printf("\nPrograma encerrado.\n");
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                break;
        }

    } while (opcao != 5);

    return 0;
}