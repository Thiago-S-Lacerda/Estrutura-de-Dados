#include <stdio.h>
#include <stdlib.h>
#include "Arvore_avl.h"

Arvore* criar_Arvore(void) {
    Arvore* arv = (Arvore*)malloc(sizeof(Arvore));
    if (arv == NULL) return NULL;
    (*arv) = NULL;
    return arv;
}

static No* criarNo(struct aluno al) {
    No *folha = (No*) malloc(sizeof(No));
    if (folha == NULL)
        return NULL;            /* sem memoria disponivel */
    folha->esq = NULL;           /* todo no nasce folha */
    folha->dir = NULL;
    folha->fb = 0;               /* todo no nasce com fb igual a 0, pois e uma folha*/
    folha->dados = al;
    return folha;
}

static void liberar_no(No *no) {
    if (no == NULL)
        return;
    liberar_no(no->esq);
    liberar_no(no->dir);
    free(no);                 /* o no e liberado por ultimo */
}

void liberar(Arvore *raiz) {
    if (raiz == NULL) return;
    liberar_no(*raiz);
    free(raiz);
}

int arvore_cheia(Arvore* arv) {
    (void) arv;               /* parametro mantido por simetria com as demais */
    return 0;
}

int arvore_vazia(Arvore* arv) {
    if (arv == NULL)
        return 1;            /* arvore invalida */
    if ((*arv) == NULL)
        return 1;            /* nenhum no alocado */
    return 0;
}

// Funcoes de rotacoes (Visiveis apenas no arquivo .c):

static No* rotaciona_para_esquerda(No *pai) {
    No* novoPai = pai->dir;
    pai->dir = novoPai->esq;
    novoPai->esq = pai;
    return novoPai;
}

static No* rotaciona_para_direita(No *pai) {
    No* novoPai = pai->esq;
    pai->esq = novoPai->dir;
    novoPai->dir = pai;
    return novoPai;
}

static No* rotacionar_sub_arvore(No *pai) {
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
            } else if (neto->fb == 0) {
                pai->fb = 0;
                filho->fb = 0; 
            } else if (neto->fb == 1) {
                pai->fb = 0;
                filho->fb = -1;
            }
            neto->fb = 0;
            filho = rotaciona_para_esquerda(filho);
            pai->esq = filho;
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
            } else if (neto->fb == 0) {
                pai->fb = 0;
                filho->fb = 0; 
            } else if (neto->fb == 1) {
                pai->fb = -1;
                filho->fb = 0;
            }
            neto->fb = 0;
            filho = rotaciona_para_direita(filho);
            pai->dir = filho;
            pai = rotaciona_para_esquerda(pai);
        }
    }

    return pai;
}

/* ---------------- busca ---------------- */

static int buscarRec(No *raiz, int mat, struct aluno *al) {
    if (raiz == NULL) return 0;
    if (raiz->dados.matricula == mat) {
        *al = raiz->dados;
        return 1;
    }
    if (mat < raiz->dados.matricula)
        return buscarRec(raiz->esq, mat, al);
    return buscarRec(raiz->dir, mat, al);
}

int buscar(Arvore* raiz, int mat, struct aluno *al) {
    if (raiz == NULL || (*raiz) == NULL) return 0;
    return buscarRec((*raiz), mat, al);
}

static int buscarMaximo(No *raiz, struct aluno *al) {
    while (raiz->dir != NULL)
        raiz = raiz->dir;
    *al = raiz->dados;
    return 1;
}

static int buscarMinimo(No *raiz, struct aluno *al) {
    while (raiz->esq != NULL)
        raiz = raiz->esq;
    *al = raiz->dados;
    return 1;
}

int minimo(Arvore *raiz, struct aluno *al) {
    if (raiz == NULL || (*raiz) == NULL) return 0;
    return buscarMinimo((*raiz), al);
}

int maximo(Arvore *raiz, struct aluno *al) {
    if (raiz == NULL || (*raiz) == NULL) return 0;
    return buscarMaximo((*raiz), al);
}

/* ---------------- insercao ---------------- */

static void inserir_no(No **raiz, struct aluno al, int *flag, int *inseriu) {
    if (*raiz == NULL) {
        *raiz = criarNo(al);
        if (*raiz == NULL) { *inseriu = 0; return; }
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

/* ---------------- remocao ---------------- */

static void remover_no(No **raiz, int mat, int *flag, int *removeu);

/* Remove o proprio no recebido e devolve quem ocupa o seu
   lugar. Funcao auxiliar, visivel apenas neste arquivo. */
static No* removerRaiz(No *no, int *flag, int *removeu) {
    No *filho;
    struct aluno suc;
    if (no->esq == NULL) {      /* folha ou so filho direito */
        filho = no->dir;
        free(no);
        *flag = 0;
        *removeu = 1;
        return filho;
    }
    if (no->dir == NULL) {      /* so filho esquerdo */
        filho = no->esq;
        free(no);
        *flag = 0;
        *removeu = 1;
        return filho;
    }
    buscarMinimo(no->dir, &suc); /* dois filhos: sucessor */
    no->dados = suc;
    remover_no(&(no->dir), suc.matricula, flag, removeu);
    if (*removeu && *flag == 0) {
        no->fb--;
    }
    return no;  
}

static void remover_no(No **raiz, int mat, int *flag, int *removeu) {
    if ((*raiz) == NULL) {
        *removeu = 0;
        return;
    } 
    if ((*raiz)->dados.matricula == mat) {
        (*raiz) = removerRaiz((*raiz), flag, removeu);
        if (!(*removeu) || (*raiz) == NULL) {
            return;
        }
    } else if (mat < (*raiz)->dados.matricula) {
        remover_no(&(*raiz)->esq, mat, flag, removeu);
        if (!(*removeu)) {
            return;
        }
        if (*flag == 0) {
            (*raiz)->fb++;
        }
    } else {
        remover_no(&(*raiz)->dir, mat, flag, removeu);
        if (!(*removeu)) {
            return;
        }
        if (*flag == 0) {
            (*raiz)->fb--;
        }
    }

    if ((*raiz) != NULL) {
        (*raiz) = rotacionar_sub_arvore((*raiz));

        if (*flag == 0 && (*raiz)->fb != 0) {
            *flag = 1;
        }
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

/* ---------------- percursos e medidas ---------------- */

static void emOrdem(No *raiz) {
    if (raiz == NULL)
        return;
    emOrdem(raiz->esq);
    printf("%d ", raiz->dados.matricula);
    emOrdem(raiz->dir);
}

static void preOrdem(No *raiz) {
    if (raiz == NULL)
        return;
    printf("%d ", raiz->dados.matricula);
    preOrdem(raiz->esq);
    preOrdem(raiz->dir);
}

static int altura(No *raiz) {
    int he, hd;
    if (raiz == NULL) {
        return -1;
    }
    he = altura(raiz->esq);
    hd = altura(raiz->dir);
    if (he > hd)
        return he + 1;
    return hd + 1;
}

int altura_arvore(Arvore *arv) {
    if (arv == NULL) return -2;
    return altura((*arv));
}

void imprimir_em_ordem(Arvore *arv) {
    if (arv == NULL)  {
        printf("Arvore invalida\n");
        return;
    }
    if (arvore_vazia(arv)) {
        printf("Arvore vazia\n");
        return;
    }
    emOrdem((*arv));
    printf("\n");
}

void imprimir_em_pre_ordem(Arvore *arv) {
    if (arv == NULL)  {
        printf("Arvore invalida\n");
        return;
    }
    if (arvore_vazia(arv)) {
        printf("Arvore vazia\n");
        return;
    }
    preOrdem((*arv));
    printf("\n");
}