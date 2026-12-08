#include <stdlib.h>
#include "pile.h"

pile *newpile()
{
    pile *p = malloc(sizeof(pile));
    if (p == NULL)
    {
        return NULL;
    }
    p->top = NULL;
    p->nb = 0;
    return p;
}
void freepile(pile *p)
{
    if (p == NULL)
    {
        return;
    }
    element *e, *enext;
    for (e = p->top; e; e = enext)
    {
        enext = e->next;
        free(e);
    }
    free(p);
}
int empiler(pile *p, void *c)
{
    if (p == NULL)
    {
        return -1;
    }
    element *e = malloc(sizeof(element));
    if (e == NULL)
    {
        return -1;
    }
    e->content = c;
    e->next = p->top;
    p->top = e;
    p->nb++;
    return 0;
}
void *depiler(pile *p)
{
    if (p == NULL || p->top == NULL)
    {
        return NULL;
    }
    element *e = p->top;
    void *c = e->content;
    p->top = e->next;
    free(e);
    p->nb--;
    return c;
}
int pileEstVide(pile *p)
{
    return (p == NULL || p->nb == 0);
}
