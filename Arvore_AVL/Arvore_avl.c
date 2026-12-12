/* ArvoreBusca.c - implementacao da arvore binaria de busca
   (Aula 16). Busca, insercao e remocao percorrem um unico
   caminho da raiz para baixo: custo O(h). */
#include <stdio.h>
#include <stdlib.h>
#include "Arvore_avl.h"

typedef struct no {
    int fb;             /* fator de balanceamento de cada no*/
    struct no *esq;     /* chaves menores */
    struct no *dir;     /* chaves maiores */
    struct aluno dados; /* tipo armazenado por cada no*/
} No;

Arvore* criar_Arvore() {
    Arvore* arvore = (Arvore*)malloc(sizeof(Arvore));
    if (arvore == NULL) return NULL;
    (*arvore) = NULL;
    return arvore;
}

No* criarNo() {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL)
        return NULL;            /* sem memoria disponivel */
    novo->esq = NULL;           /* todo no nasce folha */
    novo->dir = NULL;
    novo->fb = 0;               /* todo no nasce com fb igual a 0, pois e uma folha*/
    return novo;
}

void liberar(Arvore *raiz) {
    if (raiz == NULL || (*raiz) == NULL) {
        return;
    }
    liberar_no((*raiz));
    (*raiz) = NULL;
    free(raiz);
}

void liberar_no(No *no) {
    if (no == NULL)
        return;
    liberar(no->esq);
    liberar(no->dir);
    free(no);                 /* o no e liberado por ultimo */
}

/* ---------------- busca ---------------- */

// No* buscar(No *raiz, int chave) {
//     No *p = raiz;
//     while (p != NULL && p->chave != chave) {
//         if (chave < p->chave)
//             p = p->esq;         /* descarta a subarvore direita */
//         else
//             p = p->dir;         /* descarta a subarvore esquerda */
//     }
//     return p;                   /* NULL: chave ausente */
// }

int buscar(Arvore* raiz, int mat, struct aluno *al) {
    if (raiz == NULL || (*raiz) == NULL) return 0;
    return buscarRec((*raiz), mat, al);
}

int buscarRec(No *raiz, int mat, struct aluno *al) {
    if (raiz == NULL) return 0;
    if (raiz->dados.matricula == mat) {
        *al = raiz->dados;
        return 1;
    }
    if (mat < raiz->dados.matricula)
        return buscarRec(raiz->esq, mat, al);
    return buscarRec(raiz->dir, mat, al);
}

int minimo(Arvore *raiz, struct aluno *al) {
    if (raiz == NULL || (*raiz) == NULL) return 0;
    return buscarMinimo((*raiz), al);
}

int buscarMinimo(No *raiz, struct aluno *al) {
    while (raiz->esq != NULL)
        raiz = raiz->esq;
    *al = raiz->dados;
    return 1;
}

int maximo(Arvore *raiz, struct aluno *al) {
    if (raiz == NULL || (*raiz) == NULL) return 0;
    return buscarMaximo((*raiz), al);
}

int buscarMaximo(No *raiz, struct aluno *al) {
    while (raiz->dir != NULL)
        raiz = raiz->dir;
    *al = raiz->dados;
    return 1;
}

/* ---------------- insercao ---------------- */

int inserir(Arvore *raiz, struct aluno al) {
    if (raiz == NULL) return 0;
    int flag = 0;

    inserir_no(raiz, al, &flag);
}

void inserir_no(No **raiz, struct aluno al, int *flag) {
    if (*raiz == NULL) {
        *raiz = criarNo(al);
        *flag = 0;
        return;
    } else if (al.matricula < (*raiz)->dados.matricula) {
        inserir_no(&(*raiz)->esq, al, flag);
        if (*flag == 0) {
            (*raiz)->fb -= 1;
        }

    } else if (al.matricula > (*raiz)->dados.matricula) {
        inserir_no(&(*raiz)->dir, al, flag);
        if (*flag == 0) {
            (*raiz)->fb += 1;
        }

    }

    (*raiz) = rotacionar_sub_arvore((*raiz));

    if (*flag == 0 && (*raiz)->fb == 0) {
        *flag = 1;
    }

}

/* ---------------- remocao ---------------- */

/* Remove o proprio no recebido e devolve quem ocupa o seu
   lugar. Funcao auxiliar, visivel apenas neste arquivo. */
static No* removerRaiz(No *no) {
    No *filho, *suc;
    if (no->esq == NULL) {      /* folha ou so filho direito */
        filho = no->dir;
        free(no);
        return filho;
    }
    if (no->dir == NULL) {      /* so filho esquerdo */
        filho = no->esq;
        free(no);
        return filho;
    }
    suc = minimo(no->dir);      /* dois filhos: sucessor */
    no->chave = suc->chave;
    no->dir = remover(no->dir, suc->chave);
    return no;
}

No* remover(No *raiz, int chave) {
    if (raiz == NULL)
        return NULL;            /* chave ausente */
    if (chave < raiz->chave)
        raiz->esq = remover(raiz->esq, chave);
    else if (chave > raiz->chave)
        raiz->dir = remover(raiz->dir, chave);
    else
        raiz = removerRaiz(raiz);   /* chave encontrada */
    return raiz;
}

/* ---------------- percursos e medidas ---------------- */

void emOrdem(No *raiz) {
    if (raiz == NULL)
        return;
    emOrdem(raiz->esq);
    printf("%d ", raiz->dados.matricula);
    emOrdem(raiz->dir);
}

void preOrdem(No *raiz) {
    if (raiz == NULL)
        return;
    printf("%d ", raiz->dados.matricula);
    preOrdem(raiz->esq);
    preOrdem(raiz->dir);
}

int altura(No *raiz) {
    int he, hd;
    if (raiz == NULL)
        return -1;              /* arvore vazia */
    he = altura(raiz->esq);
    hd = altura(raiz->dir);
    if (he > hd)
        return he + 1;
    return hd + 1;
}

// Funcoes de rotacoes:

No* rotaciona_para_esquerda(No *pai) {
    No* novoPai = pai->dir;
    pai->dir = novoPai->esq;
    novoPai->esq = pai;
    return novoPai;
}

No* rotaciona_para_direita(No *pai) {
    No* novoPai = pai->esq;
    pai->esq = novoPai->dir;
    novoPai->dir = pai;
    return novoPai;
}

No* rotacionar_sub_arvore(No *pai) {
    No *filho;
    if (pai->fb == -2) {
        filho = pai->esq;
        if (filho->fb == -1) {
            pai->fb = 0;
            filho->fb = 0;
            pai = rotaciona_para_direita(pai);
        } else if (filho->fb == 0) {
            pai->fb = -1;
            filho->fb = 1;
            pai = rotaciona_para_direita(pai);
        } else {
            pai->fb = 0;
            filho->fb = 0;              // Lembrar que aqui depende do fb do neto
            filho = rotaciona_para_direita(filho);
            pai = rotaciona_para_esquerda(pai);
        }
    } else if (pai->fb == 2) {
        filho = pai->dir;
        if (filho->fb == 1) {
            pai->fb = 0;
            filho->fb = 0;
            pai = rotaciona_para_esquerda(pai);
        } else if (filho->fb == 0) {
            pai->fb = 1;
            filho->fb = -1;
            pai = rotaciona_para_esquerda(pai);
        } else {
            pai->fb = 0;
            filho->fb = 0;
            filho = rotaciona_para_esquerda(filho);
            pai = rotaciona_para_direita(pai);
        }
    }

    return pai;
}


