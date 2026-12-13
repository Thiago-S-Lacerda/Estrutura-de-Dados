#ifndef ARVORE_AVL_H
#define ARVORE_AVL_H

struct aluno {
   int matricula;
   float n1, n2, n3;
   char nome[40];
};

typedef struct no {
    int fb;             /* fator de balanceamento de cada no*/
    struct no *esq;     /* chaves menores */
    struct no *dir;     /* chaves maiores */
    struct aluno dados; /* tipo armazenado por cada no*/
} No;

typedef struct no *Arvore;

/* --- criacao e destruicao ---------------------------------- */

Arvore* criar_Arvore(void);

/* Libera todos os nos em pos-ordem. Custo O(n). */
void liberar(Arvore *raiz);

int arvore_cheia(Arvore* arv);

int arvore_vazia(Arvore* arv);

/* --- consulta: custo O(h), um no por nivel ------------------- */

/* Busca o aluno com a matricula passada e copia para a variael "al".
   Retorna 1 se achou e 0 caso contrario. Custo O(h)*/
int buscar(Arvore* raiz, int mat, struct aluno *al);

/* Copia para a variavel "al" o aluno com a menor matricula da sub-arvore.
   Retorna 1 se a arvore nao for vazia e nao nula e 0 caso contrario (nesse caso, nao ha copia do aluno) */
int minimo(Arvore *raiz, struct aluno *al);

/* Copia para a variavel "al" o aluno com a maior matricula da sub-arvore.
   Retorna 1 se a arvore nao for vazia e nao nula e 0 caso contrario (nesse caso, nao ha copia do aluno) */
int maximo(Arvore *raiz, struct aluno *al);

/* --- insercao ----------------------------------------------- */
int inserir(Arvore *raiz, struct aluno al);

/* --- remocao ------------------------------------------------ */
int remover(Arvore *raiz, int mat);

/* --- percursos e medidas: custo O(n) ------------------------ */

/* Em-ordem: imprime as chaves em ordem crescente. */
void imprimir_em_ordem(Arvore *arv);

/* Pre-ordem: a raiz antes das subarvores; mostra a forma. */
void imprimir_em_pre_ordem(Arvore *arv);

/* Arestas do caminho mais longo ate uma folha. */
int altura_arvore(Arvore *arv);

#endif