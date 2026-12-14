#include "menu.h"
#include "Arvore_avl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void menu() {
    int resp;
    int sistema = 1;

    Arvore *arv = criar_Arvore();
    
    struct aluno a;
    if (arv == NULL) {
        printf("Não foi possivel criar a arvore\n");
        return;
    }

    printf("\033[2J\033[H");

    while (sistema) {
        int mat;
        printf("\n================================\n");
        printf("\t      MENU\n");
        printf("<1> : Adicionar aluno na arvore\n");
        printf("<2> : Remover aluno da arvore\n");
        printf("<3> : Buscar item na arvore\n");
        printf("<4> : Funcoes Gerais\n");
        printf("<5> : Encerrar Programa\n");
        printf("\n================================\n");
        printf("Digite o que voce quer fazer: ");
        scanf("%d", &resp);
        switch (resp) {
            case 1:
                criar_aluno(&a);
                printf("\033[2J\033[H");
                if (!inserir(arv, a)) {
                    printf("Nao foi possivel inserir o aluno na arvore.\n");
                } else {
                    printf("\nArvore apos a insercao:\n");
                    imprimir_arvore(arv);
                }
                break;
            case 2:
                printf("\033[2J\033[H");
                printf("Digite a matricula do aluno a ser removido: ");
                scanf("%d", &mat);
                if (!remover(arv, mat)) {
                    printf("Nao foi possivel remover da arvore\n");
                } else {
                    printf("\nArvore apos a remocao:\n");
                    imprimir_arvore(arv);
                }
                break;
            case 3:
                printf("\033[2J\033[H");
                printf("Digite a matricula do aluno a ser buscado: ");
                scanf("%d", &mat);
                if (!buscar(arv, mat, &a)) {
                    printf("Não foi possivel consultar o aluno\n");
                    break;
                }
                imprime_aluno_buscado(&a);
                break;
            case 4:
                caso4(arv, &a);
                break;
            default:
                if (resp == 5) {
                    sistema = 0;
                } else {
                    printf("\033[2J\033[H");
                    printf("Digito invalido\n");
                }
                break;
        }
    }
    liberar(arv);
}

void caso4(Arvore *arv, struct aluno *al) {
    int resp;
    int tam;
    printf("\033[2J\033[H");
    printf("\n================================\n");
    printf("\t      MENU\n");
    printf("<1> : Tamanho da arvore\n");
    printf("<2> : Verificar se a arvore esta cheia\n");
    printf("<3> : Verificar se a arvore esta vazia\n");
    printf("<4> : Verificar o aluno com a menor matricula\n");
    printf("<5> : Verificar o aluno com a maior matricula\n");
    printf("<6> : Imprimir em ordem\n");
    printf("<7> : Imprimir em pre ordem\n");
    printf("<8> : Verificar a altura da arvore\n");
    printf("<9> : Voltar\n");
    printf("\n================================\n");
    printf("Digite o que voce quer fazer: ");
    scanf("%d", &resp);
    printf("\033[2J\033[H");
    switch (resp) {
        case 1:
            printf("\033[2J\033[H");
            tam = tamanho(arv);
            if (tam != -1) {
                printf("Tamanho da arvore: %d\n", tam);
            } else {
                printf("Arvore nao existe\n");
            }
            break;
        case 2:
            printf("\033[2J\033[H");
            if (arvore_cheia(arv)) {
                printf("A arvore esta cheia\n");
            } else {
                printf("A arvore nao esta cheia\n");
            }
            break;
        case 3:
            printf("\033[2J\033[H");
            if (arvore_vazia(arv)) {
                printf("A arvore esta vazia\n");
            } else {
                printf("A arvore nao esta vazia\n");
            }
            break;
        case 4:
            printf("\033[2J\033[H");
            if (!minimo(arv, al)) {
                printf("Arvore invalida ou vazia\n");
                break;
            }
            imprime_aluno_buscado(al);
            break;
        case 5:
            printf("\033[2J\033[H");
            if (!maximo(arv, al)) {
                printf("Arvore invalida ou vazia\n");
                break;
            }
            imprime_aluno_buscado(al);
            break;
        case 6:
            printf("\033[2J\033[H");
            imprimir_em_ordem(arv);
            break;
        case 7:
            printf("\033[2J\033[H");
            imprimir_em_pre_ordem(arv);
            break;
        case 8:
            printf("\033[2J\033[H");
            tam = altura_arvore(arv);
            if (tam == -2) {
                printf("Arvore invalida\n");
            } else if (tam == -1) {
                printf("Arvore vazia\n");
            } else {
                printf("A altura da arvore é: %d\n", tam);
            }
            break;
        default:
            if (resp != 9) {
                printf("\033[2J\033[H");
                printf("Digito invalido\n");
                break;
            }
            break;
    }
}

void criar_aluno(struct aluno *al) {
    int matricula = 0;
    char nome[40] = "";
    float nota1 = 0, nota2 = 0, nota3 = 0;

    printf("\033[2J\033[H");
    printf("Digite a matricula do aluno: ");
    scanf("%d", &matricula);
    printf("Digite o nome do aluno: ");
    scanf("%s", nome);
    printf("Digite as 3 notas do aluno; (exemplo: n1/n2/n3)\nDigite aqui: ");
    scanf("%f/%f/%f", &nota1, &nota2, &nota3);

    al->matricula = matricula;
    strcpy(al->nome, nome);
    al->n1 = nota1;
    al->n2 = nota2;
    al->n3 = nota3;
}

void imprime_aluno_buscado(struct aluno *al) {
    printf("\033[2J\033[H");
    printf("\n================================\n");
    printf("Matricula do aluno buscado: %d\n", al->matricula);
    printf("Nome do aluno buscado: %s\n", al->nome);
    printf("Nota 1 do aluno buscado: %.2f\n", al->n1);
    printf("Nota 2 do aluno buscado: %.2f\n", al->n2);
    printf("Nota 3 do aluno buscado: %.2f\n", al->n3);
    printf("\n================================\n");
    printf("Pressione Qualquer tecla para continuar: ");
    getchar();
    getchar();
    printf("\033[2J\033[H");
}
