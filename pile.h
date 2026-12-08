typedef struct element
{
    void *content;
    struct element *next;
} element;
typedef struct pile
{
    element *top;
    unsigned nb;
} pile;

pile *newpile();
void freepile(pile *p);
int empiler(pile *p, void *c);
void *depiler(pile *p);
int pileEstVide(pile *p);