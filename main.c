#include <stdio.h>
#include <stdlib.h>

#include "queue.h"

#define CHECKOUTS 3

static int caixa_mais_curto(Queue *filas[], const int abertos[])
{
    int escolhido = -1;
    int menor_tamanho = -1;

    for (int i = 0; i < CHECKOUTS; i++)
    {
        if (abertos[i])
        {
            int tam = q_size(filas[i]);
            if (escolhido == -1 || tam < menor_tamanho)
            {
                escolhido = i;
                menor_tamanho = tam;
            }
        }
    }

    return escolhido;
}

int main(void)
{
    FILE *arq = fopen("events.txt", "r");
    if (arq == NULL)
    {
        fprintf(stderr, "Erro ao abrir events.txt\n");
        return 1;
    }

    Queue *filas[CHECKOUTS];
    int abertos[CHECKOUTS];

    for (int i = 0; i < CHECKOUTS; i++)
    {
        filas[i] = q_create();
        abertos[i] = 1;
        if (filas[i] == NULL)
        {
            fprintf(stderr, "Erro ao alocar fila do caixa %d\n", i);
            for (int j = 0; j < i; j++)
            {
                q_free(filas[j]);
            }
            fclose(arq);
            return 1;
        }
    }

    char evento;
    while (fscanf(arq, " %c", &evento) == 1)
    {
        if (evento == 'C')
        {
            int senha;
            if (fscanf(arq, "%d", &senha) == 1)
            {
                int destino = caixa_mais_curto(filas, abertos);
                if (destino != -1)
                {
                    q_enqueue(filas[destino], senha);
                    printf("Cliente %d -> caixa %d\n", senha, destino);
                }
            }
        }
        else if (evento == 'A')
        {
            for (int i = 0; i < CHECKOUTS; i++)
            {
                if (abertos[i])
                {
                    if (q_size(filas[i]) > 0)
                    {
                        int senha = q_dequeue(filas[i]);
                        printf("Caixa %d atende %d\n", i, senha);
                    }
                    else
                    {
                        printf("Caixa %d sem clientes\n", i);
                    }
                }
            }
        }
        else if (evento == 'F')
        {
            int caixa_fechado;
            if (fscanf(arq, "%d", &caixa_fechado) == 1)
            {
                abertos[caixa_fechado] = 0;
                printf("Caixa %d fechado\n", caixa_fechado);

                while (q_size(filas[caixa_fechado]) > 0)
                {
                    int senha = q_dequeue(filas[caixa_fechado]);
                    int destino = caixa_mais_curto(filas, abertos);
                    if (destino != -1)
                    {
                        q_enqueue(filas[destino], senha);
                        printf("Cliente %d -> caixa %d\n", senha, destino);
                    }
                }
            }
        }
    }

    printf("Situacao final\n");
    for (int i = 0; i < CHECKOUTS; i++)
    {
        if (!abertos[i])
        {
            printf("Caixa %d: fechado\n", i);
        }
        else if (q_size(filas[i]) == 0)
        {
            printf("Caixa %d: vazio\n", i);
        }
        else
        {
            printf("Caixa %d:", i);
            int total = q_size(filas[i]);
            for (int k = 0; k < total; k++)
            {
                int senha = q_dequeue(filas[i]);
                printf(" %d", senha);
                q_enqueue(filas[i], senha);
            }
            printf("\n");
        }
    }

    for (int i = 0; i < CHECKOUTS; i++)
    {
        q_free(filas[i]);
    }

    fclose(arq);
    return 0;
}
