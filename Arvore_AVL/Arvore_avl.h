/* ============================================================
   ArvoreBusca.h
   Estrutura de Dados I - UFPB - Aula 16
   Arvore binaria de busca (ABB): para todo no x, toda chave da
   subarvore esquerda e menor que x->chave e toda chave da
   subarvore direita e maior.

   Referencias: CORMEN et al., capitulo 12; WEISS, capitulo 4.
   O codigo segue os slides da aula (forma classica dos
   algoritmos), e nao o codigo do livro do Backes.

   Convencoes:
   - a arvore e acessada por um ponteiro No *raiz;
   - arvore vazia equivale a raiz == NULL;
   - chaves distintas: inserir uma chave repetida nao altera
     a arvore;
   - funcoes que podem mudar a raiz devolvem a nova raiz da
     subarvore, e o chamador reatribui o ponteiro:
         raiz = inserir(raiz, 50);
         raiz = remover(raiz, 50);
   - altura de uma folha = 0; altura da arvore vazia = -1.

   O tipo No continua visivel, como na pasta 10, porque os
   slides e os exercicios percorrem a arvore pelos campos.
   Aqui, porem, a arvore so deve ser alterada pelas funcoes
   inserir e remover: uma ligacao feita a mao pode quebrar a
   propriedade da ABB.
   ============================================================ */

#ifndef ARVORE_BUSCA_H
#define ARVORE_BUSCA_H

struct aluno {
   int matricula;
   float n1, n2, n3;
   char nome[40];
};

typedef struct No* Arvore;

/* --- criacao e destruicao ---------------------------------- */

Arvore* criar_Arvore();

/* Aloca um no folha com a chave dada; NULL se o malloc falhar. */
No* criarNo(struct aluno al);

/* Libera todos os nos em pos-ordem. Depois da chamada, quem
   chamou deve fazer raiz = NULL. Custo O(n). */
void liberar(Arvore *raiz);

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
void emOrdem(No *raiz);

/* Pre-ordem: a raiz antes das subarvores; mostra a forma. */
void preOrdem(No *raiz);

/* Arestas do caminho mais longo ate uma folha. */
int altura(No *raiz);

#endif
