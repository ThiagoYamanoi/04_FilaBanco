#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include"queue.h"

int atender(t_queue *geral, t_queue *prioridade, int *cont, char *nome) {
    if (!is_empty(prioridade) && (*cont < 3 || is_empty(geral))) {
        if (*cont < 3) (*cont)++;
        return out(prioridade, nome);
    }
    if (!is_empty(geral)) {
        *cont = 0;
        return out(geral, nome);
    }
    return 0;
}

int main() {
    t_queue *geral = create_queue(1000);
    t_queue *prioridade = create_queue(1000);
    char (*atendidos)[100] = NULL;
    int quantidade = 0, cont = 0;
    char comando, nome[100];

    while (scanf(" %c", &comando) == 1 && comando != 'f') {
        if (comando == 'g' || comando == 'p') {
            scanf(" %99[^\n]", nome);
            if (comando == 'g') in(geral, nome);
            else in(prioridade, nome);
        } else if (comando == 's') {
            if (atender(geral, prioridade, &cont, nome)) {
                atendidos = realloc(atendidos, sizeof(*atendidos) * (quantidade + 1));
                strcpy(atendidos[quantidade], nome);
                quantidade++;
            }
        }
    }

    for (int i = 0; i < quantidade; i++) printf("%s\n", atendidos[i]);
    free(atendidos);

    destroy(geral);

    destroy(prioridade);
    
    return 0;
}
