#ifndef ARVORE_AVL_H
#define ARVORE_AVL_H

/* Tipo armazenado pela arvore*/
struct aluno {
   int matricula;
   float n1, n2, n3;
   char nome[40];
};

/* Definicao do tipo opaco*/
typedef struct no *Arvore;

/* --- criacao e destruicao ---------------------------------- */

/* Devolve um ponteiro para a raiz da arvore. Devolve NULL se a alocacao falhar*/
Arvore* criar_Arvore(void);

/* Libera todos os nos em pos-ordem. Custo O(n). */
void liberar(Arvore *raiz);

/* --- estagio da arvore -------------------------------------- */

/* Verifica se a arvore esta cheia, sempre devolve 0 (apenas mantendo o mesmo contrato)*/
int arvore_cheia(Arvore* arv);

/* Verifica se a arvore esta vazia, ou seja, (*raiz) == NULL*/
int arvore_vazia(Arvore* arv);

/* --- consulta: custo O(h), um no por nivel ------------------- */

/* Busca o aluno com a matricula passada e copia para a variavel "al".
   Retorna 1 se achou e 0 caso contrario. Custo O(h), no caso da arvore AVL, e garantido que a
   busca SEMPRE sera O(h) devido ao balanceamento, algo que nao temos na arvore tradicional.
   h e a altura da arvore*/
int buscar(Arvore* raiz, int mat, struct aluno *al);

/* Copia para a variavel "al" o aluno com a menor matricula da sub-arvore.
   Retorna 1 se a arvore nao for vazia e nao nula e 0 caso contrario (nesse caso, nao ha copia do aluno).
   Custo O(h)*/
int minimo(Arvore *raiz, struct aluno *al);

/* Copia para a variavel "al" o aluno com a maior matricula da sub-arvore.
   Retorna 1 se a arvore nao for vazia e nao nula e 0 caso contrario (nesse caso, nao ha copia do aluno).
   Custo O(h)*/
int maximo(Arvore *raiz, struct aluno *al);

/* --- insercao ----------------------------------------------- */

/* Insere recursivamente o aluno passado na funcao.
   Depois de inserir, altera os fatores de balanceamento (fb) e ao mesmo tempo verifica se precisa
   rebalancear a arvore (rotacionar os nos). Custo O(h), mas acaba sendo um pouquinho mais custoso que a insercao
   numa arvore tradicional, ja que, caso precise, tem que rotacionar os nos desbalanceados*/
int inserir(Arvore *raiz, struct aluno al);

/* --- remocao ------------------------------------------------ */

/* Remove recursivamente o aluno com a matricula passada.
   Depois de remover, altera os fatores de balanceamento (fb) e ao mesmo tempo verifica se precisa
   rebalancear a arvore (rotacionar os nos). Custo O(h), mas acaba sendo um pouquinho mais custoso que a remocao
   numa arvore tradicional, ja que, caso precise, tem que rotacionar os nos desbalanceados*/
int remover(Arvore *raiz, int mat);

/* --- percursos e medidas: custo O(n) ------------------------ */

/* Percorre todos os nos recursivamente em ordem e retorna a quantidade de nos na arvore*/
int tamanho(Arvore *arv);

/* Em-ordem: imprime as chaves em ordem crescente.*/
void imprimir_em_ordem(Arvore *arv);

/* Pre-ordem: a raiz antes das subarvores; mostra a forma. */
void imprimir_em_pre_ordem(Arvore *arv);

/* Imprime todos os nos com seus atributos*/
void imprimir_arvore(Arvore *arv);

/* Arestas do caminho mais longo ate uma folha. */
int altura_arvore(Arvore *arv);

#endif