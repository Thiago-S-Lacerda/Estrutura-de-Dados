#ifndef MENU_FILA_H
#define MENU_FILA_H
#include "Arvore_avl.h"

void menu();

/* Verifica todas as funções gerais implementadas na arvore*/
void caso4(Arvore *arv, struct aluno *al);

/* Cria Um aluno e escreve na variável passada*/
void criar_aluno(struct aluno *al);

/* Imprime os campos do aluno passado*/
void imprime_aluno_buscado(struct aluno *al);

#endif