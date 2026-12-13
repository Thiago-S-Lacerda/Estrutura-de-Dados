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

No* criarNo(struct aluno al) {
    No *folha = (No*) malloc(sizeof(No));
    if (folha == NULL)
        return NULL;            /* sem memoria disponivel */
    folha->esq = NULL;           /* todo no nasce folha */
    folha->dir = NULL;
    folha->fb = 0;               /* todo no nasce com fb igual a 0, pois e uma folha*/
    folha->dados = al;
    return folha;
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
    liberar_no(no->esq);
    liberar_no(no->dir);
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
    int flag = 0, inseriu = 1;

    inserir_no(raiz, al, &flag, &inseriu);

    if (inseriu) {
        return 1;
    } else {
        return 0;
    }
}

void inserir_no(No **raiz, struct aluno al, int *flag, int *inseriu) {
    if (*raiz == NULL) {
        *raiz = criarNo(al);
        *flag = 0;
        return;
    } else if ((*raiz)->dados.matricula == al.matricula) {
        *inseriu = 0;
        return;
    } else if (al.matricula < (*raiz)->dados.matricula) {
        inserir_no(&(*raiz)->esq, al, flag, inseriu);
        if (!(*inseriu)) {
            return;
        }
        if (*flag == 0) {
            (*raiz)->fb -= 1;
        }

    } else if (al.matricula > (*raiz)->dados.matricula) {
        inserir_no(&(*raiz)->dir, al, flag, inseriu);
        if (!(*inseriu)) {
            return;
        }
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

// No* remove_no(No *raiz, int mat, int *flag) {
//     if (raiz == NULL)
//         return NULL;            /* chave ausente */
//     if (mat < raiz->dados.matricula)
//         raiz->esq = remove_no(raiz->esq, mat);
//     else if (mat > raiz->dados.matricula)
//         raiz->dir = remove_no(raiz->dir, mat);
//     else
//         raiz = removerRaiz(raiz);   /* chave encontrada */
//     return raiz;
// }

void remover_no(No **raiz, int mat, int *flag, int *removeu) {
    if ((*raiz) == NULL) {
        *removeu = 0;
        return;
    } else if (mat < (*raiz)->dados.matricula) {
        if ((*raiz)->esq->dados.matricula == mat) {
            (*raiz)->esq = removerRaiz((*raiz)->esq, flag, removeu);
        } else {
            remover_no(&(*raiz)->esq, mat, flag, removeu);
        }
        if (!(*removeu)) {
            return;
        }
        if (flag == 0) {
            (*raiz)->fb++;
        }
    } else if (mat > (*raiz)->dados.matricula) {
        if ((*raiz)->dir->dados.matricula == mat) {
            (*raiz)->dir = removerRaiz((*raiz)->dir, flag, removeu);
        } else {
            remover_no(&(*raiz)->dir, mat, flag, removeu);
        }
        
        if (!(*removeu)) {
            return;
        }
        if (flag == 0) {
            (*raiz)->fb--;
        }
    }

    rotacionar_sub_arvore((*raiz));

    if (*flag == 0 && (*raiz)->fb != 0) {
        *flag = 1;
    }
}

int remover(Arvore *raiz, int mat) {
    if (raiz == NULL || (*raiz) == NULL) return 0;
    int flag = 0, removeu = 1;

    remover_no(raiz, mat, &flag, &removeu);
    if (removeu) {
        return 1;
    } else {
        return 0;
    }

}

/* Remove o proprio no recebido e devolve quem ocupa o seu
   lugar. Funcao auxiliar, visivel apenas neste arquivo. */
No* removerRaiz(No *no, int *flag, int *removeu) {
    No *filho;
    struct aluno suc;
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
    if (buscarMinimo(no->dir, &suc)) { /* dois filhos: sucessor */
        no->dados = suc;
        remover_no(&(no->dir), suc.matricula, flag, removeu);
        return no;
    } else {
        *removeu = 0;
        return no;
    }     
    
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

// Funcoes de rotacoes (Visiveis apenas no arquivo .c):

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
    No *filho, *neto;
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
        } else if (filho->fb == 1) {
            neto = filho->dir;
            if (neto->fb == -1) {
                pai->fb = 1;
                filho->fb = 0;
                neto->fb = 0;
            } else if (neto->fb == 0) {
                pai->fb = 0;
                filho->fb = -1; 
            } else if (neto->fb == 1) {
                pai->fb = 0;
                filho->fb = -1;
                neto->fb = 0; 
            }
            filho = rotaciona_para_esquerda(filho);
            pai = rotaciona_para_direita(pai);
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
        } else if (filho->fb == -1) {
            neto = filho->esq;
            if (neto->fb == -1) {
                pai->fb = 0;
                filho->fb = 1;
                neto->fb = 0;
            } else if (neto->fb == 0) {
                pai->fb = 0;
                filho->fb = 0; 
            } else if (neto->fb == 1) {
                pai->fb = -1;
                filho->fb = 0;
                neto->fb = 0; 
            }
            filho = rotaciona_para_direita(filho);
            pai = rotaciona_para_esquerda(pai);
        }
    }

    return pai;
}


