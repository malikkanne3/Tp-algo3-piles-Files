#include <stdio.h>

#define MAX 5  


struct File {
    int tab[MAX];
    int debut, fin, nb;
};

void init(struct File *f) {
    f->debut = 0;
    f->fin = -1;
    f->nb = 0;
}

int vide(struct File *f) { return f->nb == 0; }
int pleine(struct File *f) { return f->nb == MAX; }

void enfiler(struct File *f, int x) {
    if (pleine(f)) {
        printf("File pleine!\n");
        return;
    }
    f->fin = (f->fin + 1) % MAX;
    f->tab[f->fin] = x;
    f->nb++;
}

int defiler(struct File *f) {
    if (vide(f)) {
        printf("File vide!\n");
        return -1;
    }
    int x = f->tab[f->debut];
    f->debut = (f->debut + 1) % MAX;
    f->nb--;
    return x;
}

void afficher(struct File f) {
    if (vide(&f)) {
        printf("Vide\n");
        return;
    }
    
    printf("File: ");
    int i = f.debut;
    for (int c = 0; c < f.nb; c++) {
        printf("%d ", f.tab[i]);
        i = (i + 1) % MAX;
    }
    printf("\n");
}


int taille(struct File *f) {
    return f->nb;
}


int identiques(struct File *a, struct File *b) {
    if (taille(a) != taille(b)) return 0;
    

    struct File ta, tb;
    init(&ta); init(&tb);
    
    int ok = 1;
    
    
    while (!vide(a)) {
        int x = defiler(a);
        int y = defiler(b);
        
        enfiler(&ta, x);
        enfiler(&tb, y);
        
        if (x != y) ok = 0;
    }
    

    while (!vide(&ta)) {
        enfiler(a, defiler(&ta));
        enfiler(b, defiler(&tb));
    }
    
    return ok;
}

int main() {
    struct File f1, f2;
    init(&f1);
    init(&f2);
    
    int choix, val;
    
    printf("=== MANIPULATION DE FILES ===\n\n");
    
    do {
        printf("\n1. Enfiler\n2. Defiler\n3. Afficher\n4. Taille\n5. Comparer\n6. Test circulation\n7. Quitter\n> ");
        scanf("%d", &choix);
        
        if (choix == 1) {
            printf("Valeur: ");
            scanf("%d", &val);
            enfiler(&f1, val);
        }
        else if (choix == 2) {
            val = defiler(&f1);
            if (val != -1) printf("Defile: %d\n", val);
        }
        else if (choix == 3) {
            printf("File 1: ");
            afficher(f1);
        }
        else if (choix == 4) {
            printf("Taille: %d elements\n", taille(&f1));
        }
        else if (choix == 5) {
            
            printf("Remplir la deuxieme file (3 valeurs):\n");
            for (int i = 0; i < 3; i++) {
                scanf("%d", &val);
                enfiler(&f2, val);
            }
            
            printf("File 2: ");
            afficher(f2);
            
            if (identiques(&f1, &f2))
                printf("Files identiques\n");
            else
                printf("Files differentes\n");
            
            init(&f2);  
        }
        else if (choix == 6) {
            printf("\n--- Test file circulaire ---\n");
            struct File fc;
            init(&fc);
            
            
            for (int i = 1; i <= 5; i++) {
                enfiler(&fc, i * 10);
            }
            printf("File pleine: ");
            afficher(fc);
            
        
            defiler(&fc);
            defiler(&fc);
            printf("Apres 2 defilements: ");
            afficher(fc);
            
            
            enfiler(&fc, 60);
            enfiler(&fc, 70);
            printf("Apres 2 nouveaux enfilements: ");
            afficher(fc);
        }
        
    } while (choix != 7);
    
    return 0;
}