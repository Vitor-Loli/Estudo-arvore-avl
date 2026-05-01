#include <stdio.h>
#include <stdlib.h>
#include "mapa.h"

typedef struct smapa {
    int chave;
    int conteudo;
    int bf;
    struct smapa* esq;
    struct smapa* dir;
} Mapa;

static Mapa* cria_no(int c, int novodado) {
    Mapa* novo = (Mapa*) malloc(sizeof(Mapa));
    if (novo == NULL) {
        fprintf(stderr, "Erro: Falha na alocação de memória.\n");
        exit(1);
    }
    novo->chave = c;
    novo->conteudo = novodado;
    novo->bf = 0;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

Mapa* cria(void) {
    return NULL;
}

static Mapa* rotaciona_dir(Mapa* m) {
    Mapa* aux = m->esq;
    m->esq = aux->dir;
    aux->dir = m;
    if (aux->bf == -1) {
        m->bf = 0;
        aux->bf = 0;
    } else {
        m->bf = -1;
        aux->bf = 1;
    }
    return aux;
}

static Mapa* rotaciona_esq(Mapa* m) {
    Mapa* aux = m->dir;
    m->dir = aux->esq;
    aux->esq = m;
    if (aux->bf == 1) {
        m->bf = 0;
        aux->bf = 0;
    } else {
        m->bf = 1;
        aux->bf = -1;
    }
    return aux;
}

static Mapa* corrige_dir(Mapa* m) {
    m->esq = rotaciona_esq(m->esq);
    return rotaciona_dir(m);
}

static Mapa* corrige_esq(Mapa* m) {
    m->dir = rotaciona_dir(m->dir);
    return rotaciona_esq(m);
}

static Mapa* insere2(Mapa* m, int chave, int novodado, int* cresceu) {
    if (m == NULL) {
        *cresceu = 1;
        return cria_no(chave, novodado);
    }
    if (chave < m->chave) {
        m->esq = insere2(m->esq, chave, novodado, cresceu);
        if (*cresceu) {
            m->bf--;
            if (m->bf == -2) {
                if (m->esq->bf == -1) {
                    m = rotaciona_dir(m);
                } else {
                    m = corrige_dir(m);
                }
                *cresceu = 0;
            } else if (m->bf == 0) {
                *cresceu = 0;
            }
        }
    } else if (chave > m->chave) {
        m->dir = insere2(m->dir, chave, novodado, cresceu);
        if (*cresceu) {
            m->bf++;
            if (m->bf == 2) {
                if (m->dir->bf == 1) {
                    m = rotaciona_esq(m);
                } else {
                    m = corrige_esq(m);
                }
                *cresceu = 0;
            } else if (m->bf == 0) {
                *cresceu = 0;
            }
        }
    } else {
        m->conteudo = novodado;
        *cresceu = 0;
    }
    return m;
}

Mapa* insere(Mapa* m, int chave, int novodado) {
    int cresceu;
    return insere2(m, chave, novodado, &cresceu);
}

int busca(Mapa* m, int chave) {
    if (m == NULL) return 0;
    if (chave < m->chave) return busca(m->esq, chave);
    if (chave > m->chave) return busca(m->dir, chave);
    return m->conteudo;
}

int altura(Mapa* m) {
    if (m == NULL) return 0;
    int h_esq = altura(m->esq);
    int h_dir = altura(m->dir);
    return 1 + (h_esq > h_dir ? h_esq : h_dir);
}

void destroi(Mapa* m) {
    if (m != NULL) {
        destroi(m->esq);
        destroi(m->dir);
        free(m);
    }
}

// Função auxiliar
void debug_mostra_mapa(Mapa* m) {
    mostra(m);
}

int debug_altura(Mapa* m) {
    return altura(m);
}

static void mostra_mapa_int_aux(Mapa* m, int nivel) {
    if (m != NULL) {
        mostra_mapa_int_aux(m->dir, nivel + 1);
        for (int i = 0; i < nivel; i++) printf("    ");
        printf("%d\n", m->chave);
        mostra_mapa_int_aux(m->esq, nivel + 1);
    }
}

void mostra(Mapa* m) {
    mostra_mapa_int_aux(m, 0);
    printf("\n");
}

Mapa* retira(Mapa* m, int chave) {
    if (m == NULL) return NULL;
    if (chave < m->chave) {
        m->esq = retira(m->esq, chave);
    } else if (chave > m->chave) {
        m->dir = retira(m->dir, chave);
    } else {
        if (m->esq == NULL) {
            Mapa* temp = m->dir;
            free(m);
            return temp;
        } else if (m->dir == NULL) {
            Mapa* temp = m->esq;
            free(m);
            return temp;
        }
        Mapa* temp = m->dir;
        while (temp->esq != NULL) temp = temp->esq;
        m->chave = temp->chave;
        m->conteudo = temp->conteudo;
        m->dir = retira(m->dir, temp->chave);
    }
    return m;
}

// Função para verificar igualdade
int iguais(Mapa* m1, Mapa* m2) {
    if (m1 == NULL && m2 == NULL) return 1;
    if (m1 == NULL || m2 == NULL) return 0;
    return (m1->chave == m2->chave) && iguais(m1->esq, m2->esq) && iguais(m1->dir, m2->dir);
}