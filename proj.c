#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pile.h"
typedef struct noeud
{
    char valeur[250];
    struct noeud *gauche;
    struct noeud *droite;
} noeud;

noeud *creer_arbre(FILE *f)
{
    char ligne[250];
    if (fgets(ligne, sizeof(ligne), f) == NULL)
    {
        return NULL;
    }
    ligne[strcspn(ligne, "\n")] = '\0';
    if (strcmp(ligne, "NULL") == 0)
    {
        return NULL;
    }
    noeud *n = malloc(sizeof(noeud));
    if (n == NULL)
    {
        printf("erreur d'allocation !");
        return NULL;
    }
    strcpy(n->valeur, ligne);
    n->gauche = creer_arbre(f);
    n->droite = creer_arbre(f);
    return n;
}

noeud *creer_arbre2(FILE *f)
{
    char ligne[256];
    if (fgets(ligne, sizeof(ligne), f) == NULL)
    {
        return NULL;
    }
    ligne[strcspn(ligne, "\n")] = '\0';
    pile *p = newpile();
    noeud *n = malloc(sizeof(noeud));
    if (n == NULL)
    {
        printf("erreur d'allocation !");
        return NULL;
    }
    strcpy(n->valeur, ligne);
    noeud *r = n;
    while (n != NULL || !pileEstVide(p))
    {
        while (n != NULL)
        {
            fgets(ligne, sizeof(ligne), f);
            ligne[strcspn(ligne, "\n")] = '\0';
            if (strcmp(ligne, "NULL") == 0)
            {
                n->gauche = NULL;
                empiler(p, n);
                n = NULL;
            }
            else
            {
                noeud *g = malloc(sizeof(noeud));
                if (g == NULL)
                {
                    printf("erreur d'allocation!");
                    return NULL;
                }
                strcpy(g->valeur, ligne);
                n->gauche = g;
                empiler(p, n);
                n = g;
            }
        }
        if (fgets(ligne, sizeof(ligne), f) == NULL)
        {
            freepile(p);
            return r;
        }
        ligne[strcspn(ligne, "\n")] = '\0';
        n = depiler(p);
        if (strcmp(ligne, "NULL") == 0)
        {
            n->droite = NULL;
            n = NULL;
        }
        else
        {
            noeud *d = malloc(sizeof(noeud));
            if (d == NULL)
            {
                printf("erreur d'allocation!");
                return NULL;
            }
            strcpy(d->valeur, ligne);
            n->droite = d;
            n = d;
        }
    }
    freepile(p);
    return r;
}


int saisir(int test)
{
    int k = -1;
    if (test)
    {
        while (scanf("%d", &k) != 1 || (k != 0 && k != 1))
        {
            while (getchar() != '\n')
                ;
            printf("repondre par 0 ou 1: ");
        }
    }
    else
    {
        while (scanf("%d", &k) != 1 || (k != 0 && k != 1 && k != 2))
        {
            while (getchar() != '\n')
                ;
            printf("repondre par 0 ou 1 ou 2: ");
        }
    }

    return k;
}

noeud *retour(pile *p)
{
    noeud *precedente = depiler(p);

    if (precedente != NULL)
        return precedente;
} // fonction supplémentaire

noeud *parcoursarbre(noeud *r, pile *p)
{
    int k;
    while (r != NULL)
    {
        if ((r->gauche == NULL) && (r->droite) == NULL)
        {
            return r;
        }
        printf("%s\n", r->valeur);
        printf("1.oui\n");
        printf("0.non\n");
        if (pileEstVide(p))
        {
            k = saisir(1);
        }
        else
        {
            printf("2.retour\n");
            k = saisir(0);
        }
        if (k == 1)
        {
            empiler(p, r);
            r = r->gauche;
        }
        else if (k == 0)
        {
            empiler(p, r);
            r = r->droite;
        }
        else
        {
            r = retour(p);
        }
    }
    return NULL;
}

void ajouter(noeud *c, char *question, char *reponsenouvelle, int o)
{
    noeud *fgauche = malloc(sizeof(noeud));
    noeud *fdroite = malloc(sizeof(noeud));
    if (o == 1)
    {
        strcpy(fgauche->valeur, reponsenouvelle);
        strcpy(fdroite->valeur, c->valeur);
    }
    else
    {
        strcpy(fgauche->valeur, c->valeur);
        strcpy(fdroite->valeur, reponsenouvelle);
    }
    fgauche->gauche = NULL;
    fgauche->droite = NULL;
    fdroite->gauche = NULL;
    fdroite->droite = NULL;
    strcpy(c->valeur, question);
    c->gauche = fgauche;
    c->droite = fdroite;
}

void parcoursarbreCorriger(noeud *r, pile *p, noeud *c)
{
    int k;
    while (r != NULL)
    {
        if ((r->gauche == NULL) && (r->droite) == NULL)
        {
            char question[250];
            int o;
            printf("quel est le question qui permet de differencier entre %s et %s (sous la forme Un...? ou bien A...? ...) ?: ", c->valeur, r->valeur);
            while (getchar() != '\n');
            fgets(question, sizeof(question), stdin);
            question[strcspn(question, "\n")] = '\0';
            printf("%s %s\n1.oui\n0.non\n", c->valeur , question);
            o = saisir(1);
            ajouter(r, question, c->valeur, o);
            return;
        }
        printf("%s %s\n", c->valeur, r->valeur);
        printf("1.oui\n");
        printf("0.non\n");
        if (pileEstVide(p))
        {
            k = saisir(1);
        }
        else
        {
            printf("2.retour\n");
            k = saisir(0);
        }
        if (k == 1)
        {
            empiler(p, r);
            r = r->gauche;
        }
        else if (k == 0)
        {
            empiler(p, r);
            r = r->droite;
        }
        else
        {
            r = retour(p);
        }
    }
    return;
}

void supprimer(noeud *c, pile *p)
{
    noeud *questionASupprimer = depiler(p);
    noeud *aux = depiler(p);
    if (aux->droite == questionASupprimer)
    {
        if (questionASupprimer->droite == c)
        {
            aux->droite = questionASupprimer->gauche;
        }
        else
        {
            aux->droite = questionASupprimer->droite;
        }
    }
    else
    {
        if (questionASupprimer->droite == c)
        {
            aux->gauche = questionASupprimer->gauche;
        }
        else
        {
            aux->gauche = questionASupprimer->droite;
        }
    }
    free(questionASupprimer);
    printf("%s est supprime \n", c->valeur);
    free(c);
} // function supplementaire

int verifier(noeud *c, pile *p, noeud *r)
{
    int d;
    char question[250];
    char reponse[250];
    if (p->nb >= 2)
    {
        printf("Vous pensez a %s ?\n1.oui\n0.non\n2.%s n'est pas adaptable avec les questions\n", c->valeur, c->valeur);
        d = saisir(0);
    }
    else
    {
        printf("Vous pensez a %s ?\n1.oui\n0.non\n", c->valeur);
        d = saisir(1);
    }

    if (d == 0)
    {
        int o;
        printf("quelle est votre proposition ?: ");
        while (getchar() != '\n')
            ;
        fgets(reponse, sizeof(reponse), stdin);
        reponse[strcspn(reponse, "\n")] = '\0';
        printf("quel est le question qui permet de differencier entre %s et %s (sous la forme Un... ou bien A...) ?: ", c->valeur, reponse);
        fgets(question, sizeof(question), stdin);
        question[strcspn(question, "\n")] = '\0';
        printf("%s %s?\n1.oui\n0.non\n", reponse, question);
        o = saisir(1);
        ajouter(c, question, reponse, o);
    }
    else if (d == 2)
    {
        int corrige;
        
        printf("voulez vous corriger ou supprimer ?\n1.corriger\n0.supprimer\n");
        corrige = saisir(1);
        if (corrige)
        {
            pile *pilecorrige;
            pilecorrige = newpile();
            parcoursarbreCorriger(r, pilecorrige, c);
        } 
        supprimer(c, p);
        
        
    }
    return d;
}

void sauvgarder(noeud *r, FILE *f)
{
    if (r == NULL)
    {
        fprintf(f, "NULL\n");
        return;
    }
    fprintf(f, "%s\n", r->valeur);
    sauvgarder(r->gauche, f);
    sauvgarder(r->droite, f);
}

void freearbre(noeud *r)
{
    if (r == NULL)
    {
        return;
    }
    freearbre(r->gauche);
    freearbre(r->droite);
    free(r);
}

int main()
{
    FILE *f;
    noeud *r, *c;
    pile *p;
    int jouer = 1, vrai;
    f = fopen("dataBase.txt", "r");
    if (f == NULL)
    {
        printf("erreur: ficher non trouve!!");
        return 1;
    }
    r = creer_arbre(f);
    fclose(f);
    while (jouer)
    {
        p = newpile();
        printf("Penser a un animal, un personnage ou un objet et clicker entre");
        getchar();
        c = parcoursarbre(r, p);
        vrai = verifier(c, p, r);
        freepile(p);
        if (vrai == 0 || vrai == 2)
        {
            FILE *new;
            new = fopen("dataBase.txt", "w");
            if (new == NULL)
            {
                printf("erreur on ne peut pas sauvgarder!");
                return 1;
            }
            sauvgarder(r, new);
            fclose(new);
        }
        printf("voulez vous rejouer ?\n1.oui\n0.non\n");
        jouer = saisir(1);
        getchar();
    }
    freearbre(r);
    return 0;
}
