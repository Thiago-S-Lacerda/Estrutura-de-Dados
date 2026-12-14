# Árvore AVL em C — Cadastro de Alunos

Projeto final da disciplina de **Estrutura de Dados I (UFPB, 2026.2)**: uma árvore AVL (árvore binária de busca auto-balanceada) implementada em C como TAD, armazenando alunos indexados pela matrícula, com inserção, remoção, busca e um menu interativo no terminal.

| | |
|---|---|
| **Aluno** | Thiago Santos de Lacerda |
| **Matrícula** | 20250019616 |
| **Algoritmo escolhido** | Algoritmo 11 — Árvore AVL |
| **Vídeo** | [LINK DO VÍDEO](https://drive.google.com/drive/folders/1Li10BllF75xfSiT7E2V-oO3JOw3RoSnZ?usp=sharing) |

---

## Como compilar

Na pasta `Arvore_AVL`, o `Makefile` cria a pasta `build/` e compila tudo (`gcc` com `-Wall -Wextra -std=c11 -g`):

```bash
make all
```

Para apagar os arquivos compilados:

```bash
make clean
```

## Como executar

```bash
./build/programa
```

Para checar vazamentos de memória:

```bash
valgrind --leak-check=full ./build/programa
```

---

## Formato da entrada

O programa é **interativo**: tudo é digitado no terminal, a partir de um menu.

```
<1> : Adicionar aluno na arvore
<2> : Remover aluno da arvore
<3> : Buscar item na arvore
<4> : Funcoes Gerais
<5> : Encerrar Programa
```

| Opção | O que digitar |
|---|---|
| `1` Adicionar | matrícula (inteiro), nome (**uma palavra**, sem espaços) e as 3 notas no formato `n1/n2/n3` (ex.: `7/6/6`) |
| `2` Remover | matrícula (inteiro) do aluno a remover |
| `3` Buscar | matrícula (inteiro) do aluno a buscar |
| `4` Funções gerais | abre um submenu (veja abaixo) |
| `5` Encerrar | sai do programa e libera toda a memória |

Submenu da opção `4`: tamanho da árvore, árvore cheia, árvore vazia, aluno de menor matrícula, aluno de maior matrícula, impressão **em ordem**, impressão em **pré-ordem**, altura da árvore e voltar.

A **chave** da árvore é a matrícula, e ela é única: inserir uma matrícula repetida é rejeitado.

### Exemplo de entrada e saída esperada

Após cada inserção ou remoção bem-sucedida, o programa **mostra a árvore** e **indica as rotações aplicadas**. Para conferir a forma da árvore também dá para usar a opção `4` → `7` (pré-ordem, só as matrículas).

Sequência de operações e o que o programa informa em cada passo:

| Operação | Digitado | Pré-ordem esperada | Mensagem de rotação |
|---|---|---|---|
| inserir 15 | `1`, `15`, `ana`, `7/6/6` | `15` | |
| inserir 10 | `1`, `10`, `bia`, `7/8/9` | `15 10` | |
| inserir 8 | `1`, `8`, `caio`, `7/6/5` | `10 8 15` | `Rotacao simples a direita no no 15` |
| inserir 20 | `1`, `20`, `davi`, `7/6/5` | `10 8 15 20` | |
| inserir 13 | `1`, `13`, `eva`, `7/6/5` | `10 8 15 13 20` | |
| inserir 25 | `1`, `25`, `fabio`, `7/8/9` | `15 10 8 13 20 25` | `Rotacao simples a esquerda no no 10` |
| inserir 18 | `1`, `18`, `gil`, `7/6/6` | `15 10 8 13 20 18 25` | |
| inserir 19 | `1`, `19`, `hugo`, `7/6/5` | `15 10 8 13 20 18 19 25` | |
| remover 10 | `2`, `10` | `15 13 8 20 18 19 25` | (nó com dois filhos, trocado pelo sucessor 13) |
| remover 8 | `2`, `8` | `18 15 13 20 19 25` | `Rotacao dupla direita-esquerda no no 15` |
| buscar 19 | `3`, `19` | mostra matrícula, nome e notas | |
| remover 1 | `2`, `1` | "Nao foi possivel remover da arvore" | (matrícula inexistente) |

Saída do programa ao inserir o aluno `8` (terceira linha da tabela):

```
Rotacao simples a direita no no 15

Arvore apos a insercao:
      15 (h=0, fb=0)
10 (h=1, fb=0)
      8 (h=0, fb=0)
```

A árvore é impressa **deitada**: a raiz fica na coluna da esquerda, a subárvore direita aparece acima de cada nó e a esquerda abaixo. Cada nó mostra `matrícula (h = altura do nó, fb = fator de balanceamento)`.

---

## Por que uma árvore AVL existe?

Uma árvore binária de busca (BST) comum tem busca, inserção e remoção em **O(h)**, onde `h` é a altura da árvore. O problema é que a BST não controla essa altura: ela depende da ordem em que os dados chegam.

Se as chaves entram já ordenadas (ou quase), cada nó só ganha um filho do mesmo lado e a árvore vira uma **lista encadeada**. Nesse caso `h = n` e todas as operações passam a custar **O(n)**.

Como não dá para garantir que os dados vão chegar "bonitinhos", surge a pergunta:

> Como manter a altura da árvore sempre pequena, independente da ordem de entrada?

A resposta da AVL é **se balancear sozinha**. A cada inserção ou remoção ela verifica se algum nó ficou desbalanceado e, se ficou, faz rotações para corrigir. Com isso, a altura fica limitada a **O(log n)** (no máximo cerca de 1,44 · log₂ n), e a busca, a inserção e a remoção custam **O(log n)** no pior caso, sempre.

---

## Como o algoritmo funciona

### Fator de balanceamento

Cada nó guarda um **fator de balanceamento (`fb`)**:

```
fb = altura(subárvore direita) − altura(subárvore esquerda)
```

| `fb` | Significado |
|:---:|---|
| `-1` | subárvore esquerda uma unidade mais alta |
| `0` | subárvores com a mesma altura |
| `1` | subárvore direita uma unidade mais alta |
| `-2` ou `2` | **desbalanceado** → precisa de rotação |

### Atualização a cada operação

1. A inserção (ou remoção) desce recursivamente até a posição correta.
2. Na **volta da recursão**, cada nó ancestral ajusta o próprio `fb` conforme o lado em que a altura mudou.
3. Se o `fb` de algum nó chegar a `2` ou `-2`, ele é rebalanceado com uma rotação.
4. Um `flag` indica quando a altura da subárvore deixou de mudar. A partir daí, os ancestrais não precisam mais alterar o `fb` e a função só retorna.

### Rotações

| Situação | `fb` do pai | `fb` do filho | Rotação |
|---|:---:|:---:|---|
| Esquerda-Esquerda | `-2` | `-1` (ou `0` na remoção) | simples à direita |
| Direita-Direita | `2` | `1` (ou `0` na remoção) | simples à esquerda |
| Esquerda-Direita | `-2` | `1` | dupla: esquerda no filho, direita no pai |
| Direita-Esquerda | `2` | `-1` | dupla: direita no filho, esquerda no pai |

Nas rotações duplas, os `fb` do pai e do filho dependem do `fb` do neto, então cada caso é tratado separadamente em `rotacionar_sub_arvore`.

### Complexidade

| Operação | BST comum (pior caso) | AVL (pior caso) |
|---|:---:|:---:|
| Busca | O(n) | **O(log n)** |
| Inserção | O(n) | **O(log n)** |
| Remoção | O(n) | **O(log n)** |
| Percursos | O(n) | O(n) |

- **Inserção:** no máximo **uma** rotação (simples ou dupla) por operação.
- **Remoção:** pode precisar de rotações em mais de um nível, até uma por nível (`O(h)` rotações). Como cada rotação é O(1), o total continua O(log n).
- A AVL faz **mais operações por inserção/remoção** que uma BST comum (atualizar `fb`, verificar desbalanceamento, rotacionar). É uma diferença de constante, e em troca ela garante que a busca nunca degenera.

---

## Estrutura do código

```c
struct aluno {
    int matricula;      /* chave de ordenação */
    float n1, n2, n3;
    char nome[40];
};

typedef struct no {
    int fb;             /* fator de balanceamento */
    struct no *esq;     /* chaves menores */
    struct no *dir;     /* chaves maiores */
    struct aluno dados;
} No;

typedef struct no *Arvore;
```

Organização como TAD:

```
Arvore_AVL/
├── include/
│   ├── Arvore_avl.h   # interface pública da árvore
│   └── menu.h         # interface do menu interativo
├── src/
│   ├── Arvore_avl.c   # implementação (inserção, remoção, rotações, busca e percursos)
│   ├── menu.c         # menu interativo no terminal
│   └── main.c         # ponto de entrada do programa
├── Documentacao_projeto.pdf   # enunciado do projeto
├── Makefile           # compilação (make / make clean)
└── README.md
```

As funções auxiliares de `Arvore_avl.c` são `static`, visíveis apenas nesse arquivo.

**Funções da interface**

- `criar_Arvore` / `liberar`: criação e destruição da árvore.
- `inserir`: insere um aluno e rebalanceia. Retorna `0` se a matrícula já existe.
- `remover`: remove por matrícula (folha, um filho ou dois filhos com sucessor em ordem) e rebalanceia.
- `buscar`: busca um aluno pela matrícula.
- `minimo` / `maximo`: aluno com a menor e a maior matrícula.
- `arvore_vazia`, `arvore_cheia`, `altura_arvore`, `tamanho_arvore`.
- `imprimir_em_ordem`, `imprimir_em_pre_ordem`: percursos que imprimem as matrículas.
- `imprimir_arvore`: desenha a árvore deitada, com altura e `fb` de cada nó.

---

## Menu interativo

O menu (`menu.c`) existe **apenas para testar todas as funções da árvore de forma interativa**: inserir, remover, buscar e usar as funções gerais (altura, tamanho, menor, maior, vazia, cheia e percursos).

Para facilitar a visualização, o menu liga as mensagens de rotação e mostra a árvore (com altura e `fb` de cada nó) logo após cada inserção ou remoção bem-sucedida.

### Limitações

O menu trabalha com **uma única árvore**. Não dá para criar uma segunda árvore nem fazer operações entre duas árvores diferentes.

A memória já é **liberada automaticamente** ao escolher a opção `5` (Encerrar Programa): o próprio código chama `liberar` no fim, então não é preciso se preocupar com isso ao usar o menu.

### Usando a árvore no seu próprio programa

A implementação (`Arvore_avl.c` / `Arvore_avl.h`) é independente do menu. Quem quiser pode ignorar o `menu.c`, escrever uma `main` própria e usar as funções diretamente, inclusive com várias árvores ao mesmo tempo. Nesse caso, a liberação passa a ser responsabilidade de quem usa: chame `liberar` para cada árvore criada.

```c
#include "Arvore_avl.h"

int main(void) {
    Arvore *arv = criar_Arvore();
    struct aluno a = {.matricula = 15, .n1 = 7, .n2 = 6, .n3 = 6, .nome = "Ana"};

    inserir(arv, a);
    imprimir_em_pre_ordem(arv);

    liberar(arv);   /* libera todos os nos e a propria arvore */
    return 0;
}
```

---

## Testes realizados

Os testes foram feitos pelo menu, conferindo o **pré-ordem com o fator de balanceamento de cada nó** a cada operação e comparando com o resultado traçado à mão, usando a sequência do exemplo acima. Ela cobre rotações simples à direita e à esquerda, rotação dupla na remoção, remoção de nó com dois filhos (substituído pelo sucessor) e remoção de matrícula inexistente. Todos os fatores de balanceamento bateram com o esperado.

### Vazamento de memória

```bash
valgrind --leak-check=full ./build/programa
```

```
total heap usage: 11 allocs, 11 frees
All heap blocks were freed -- no leaks are possible
```

---

## Dificuldades e bugs encontrados

A ideia da AVL é simples de entender, mas o código é trabalhoso, principalmente **inserção e remoção**, que têm muitos casos específicos para ajustar os fatores de balanceamento. Fazer isso de forma **recursiva** deixa tudo ainda mais confuso.

Alguns dos bugs que apareceram durante o desenvolvimento:

- **Uso incorreto de ponteiro:** acessar o `flag` (um ponteiro) sem o `*`, lendo o endereço em vez do valor. O compilador **não** avisou.
- **Ponteiro do pai não atualizado:** ao rotacionar o filho (principalmente nas rotações duplas), o ponteiro do pai não era ajustado para apontar para a nova raiz da subárvore.
- **Casos específicos de `fb`:** alguns casos de rotação (principalmente os que dependem do `fb` do neto) estavam com o fator de balanceamento errado.

Foram bugs pequenos, mas de casos que eu não tinha pensado e que eu não conseguia enxergar sozinho. Usei uma LLM como apoio para localizá-los. Depois de corrigir, refiz os testes, pedi uma revisão do código completo e rodei o Valgrind. A revisão apontou apenas melhorias de robustez e acabamento (funções internas `static`, `free` na liberação de árvore vazia, tratamento de falha do `malloc` na inserção).

---

## Referências

- Backes, A. *Estrutura de Dados Descomplicada em Linguagem C*, seções 11.6 e 11.7.
- Weiss, M. A. *Data Structures and Algorithm Analysis in C* (árvores AVL).
- [Vídeo sobre Árvore AVL - Parte 1](https://www.youtube.com/watch?v=43jDKJxRJWg)
- [Vídeo sobre Árvore AVL - Parte 2](https://www.youtube.com/watch?v=Huj6CTaaBQI)
- [Vídeo sobre o Algoritmo de Árvore AVL](https://www.youtube.com/watch?v=MeJ6l-QXv6g&t=1334s)
- [Outro vídeo sobre Árvore AVL](https://www.youtube.com/watch?v=3zmjQlJhBLM)

*Código reaproveitado de outros repositórios: exemplosed1 (Repositório criado pelo professor da disciplina, reaproveitei o código da árvore binária de busca (apenas alterei as funções)).*

---

## Quando usar uma AVL?

Use uma AVL quando as **buscas** são frequentes e você não controla a ordem de entrada dos dados. Se o conjunto é pequeno ou as chaves chegam em ordem aleatória, uma BST comum pode ser suficiente e um pouco mais simples. A AVL compensa quando é preciso a **garantia** de O(log n) no pior caso.
