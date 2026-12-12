#include "queue.h"

#include <stdlib.h>

struct queue_node
{
    int senha;
    QueueNode *proximo;
};

struct queue
{
    QueueNode *inicio;
    QueueNode *fim;
    int quantidade;
};

Queue *q_create(void)
{
    Queue *q = malloc(sizeof(Queue));
    if (q == NULL)
    {
        return NULL;
    }

    q->inicio = NULL;
    q->fim = NULL;
    q->quantidade = 0;
    return q;
}

void q_enqueue(Queue *q, int x)
{
    if (q == NULL)
    {
        return;
    }

    QueueNode *no = malloc(sizeof(QueueNode));
    if (no == NULL)
    {
        return;
    }

    no->senha = x;
    no->proximo = NULL;

    if (q->fim == NULL)
    {
        q->inicio = no;
        q->fim = no;
    }
    else
    {
        q->fim->proximo = no;
        q->fim = no;
    }

    q->quantidade++;
}

int q_dequeue(Queue *q)
{
    QueueNode *temp = q->inicio;
    int senha = temp->senha;

    q->inicio = temp->proximo;
    if (q->inicio == NULL)
    {
        q->fim = NULL;
    }

    free(temp);
    q->quantidade--;
    return senha;
}

int q_size(Queue *q)
{
    if (q == NULL)
    {
        return 0;
    }

    return q->quantidade;
}

void q_free(Queue *q)
{
    if (q == NULL)
    {
        return;
    }

    QueueNode *atual = q->inicio;
    while (atual != NULL)
    {
        QueueNode *prox = atual->proximo;
        free(atual);
        atual = prox;
    }

    free(q);
}
