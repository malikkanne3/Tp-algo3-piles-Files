#include <stdio.h>

#define MAX 100


typedef struct {
    int elements[MAX];
    int sommet;
} Pile;


void initialiser(Pile *p) {
    p->sommet = -1;
}


void empiler(Pile *p, int valeur) {
    if (p->sommet < MAX-1) {
        p->sommet++;
        p->elements[p->sommet] = valeur;
    }
}


int depiler(Pile *p) {
    if (p->sommet >= 0) {
        int val = p->elements[p->sommet];
        p->sommet--;
        return val;
    }
    return -1;
}


void afficher(Pile p) {
    printf("Contenu de la pile: ");
    for (int i = 0; i <= p.sommet; i++) {
        printf("%d ", p.elements[i]);
    }
    printf("\n");
}


int taille(Pile p) {
    return p.sommet + 1;
}


int identiques(Pile p1, Pile p2) {

    if (taille(p1) != taille(p2)) return 0;
    

    for (int i = 0; i <= p1.sommet; i++) {
        if (p1.elements[i] != p2.elements[i]) return 0;
    }
    return 1;
}


int main() {
    Pile maPile;
    int choix, valeur;
    
    initialiser(&maPile);
    
    do {
        printf("\n=== MENU ===\n");
        printf("1. Empiler un element\n");
        printf("2. Depiler un element\n");
        printf("3. Afficher la pile\n");
        printf("4. Afficher la taille de la pile\n");
        printf("5. Tester l'egalite avec une autre pile\n");
        printf("6. Quitter\n");
        printf("Votre choix: ");
        scanf("%d", &choix);
        
        switch(choix) {
            case 1:
                printf("Entrez la valeur: ");
                scanf("%d", &valeur);
                empiler(&maPile, valeur);
                break;
                
            case 2:
                valeur = depiler(&maPile);
                if (valeur != -1)
                    printf("Element depile: %d\n", valeur);
                else
                    printf("Pile vide!\n");
                break;
                
            case 3:
                afficher(maPile);
                break;
                
            case 4:
                printf("Taille de la pile: %d elements\n", taille(maPile));
                break;
                
            case 5:
                {
                    Pile autrePile;
                    initialiser(&autrePile);
                    int n;
                    
                    printf("Combien d'elements dans l'autre pile? ");
                    scanf("%d", &n);
                    
                    printf("Entrez les %d elements:\n", n);
                    for (int i = 0; i < n; i++) {
                        printf("Element %d: ", i+1);
                        scanf("%d", &valeur);
                        empiler(&autrePile, valeur);
                    }
                    
                    printf("\nVotre pile: ");
                    afficher(maPile);
                    printf("Autre pile: ");
                    afficher(autrePile);
                    
                    if (identiques(maPile, autrePile))
                        printf("Les piles sont identiques\n");
                    else
                        printf("Les piles sont differentes\n");
                }
                break;
                
            case 6:
                printf("Contenu final de la pile: ");
                afficher(maPile);
                printf("Au revoir!\n");
                break;
                
            default:
                printf("Choix invalide!\n");
        }
    } while (choix != 6);
    
    return 0;
}