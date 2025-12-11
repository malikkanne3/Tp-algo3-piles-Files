#include <stdio.h>
#include <string.h>

#define MAX 50

struct Client {
    int compte;
    char nom[30];
    char prenom[30];
    float solde;
};

struct File {
    struct Client clients[MAX];
    int debut, fin, nb;
};

void init(struct File *f) {
    f->debut = 0;
    f->fin = -1;
    f->nb = 0;
}

int vide(struct File *f) { return f->nb == 0; }
int plein(struct File *f) { return f->nb == MAX; }


void ajouter(struct File *f) {
    if (plein(f)) {
        printf("File pleine!\n");
        return;
    }
    
    struct Client c;
    
    printf("\n--- Nouveau Client ---\n");
    printf("Numero compte: ");
    scanf("%d", &c.compte);
    getchar();
    
    printf("Nom: ");
    fgets(c.nom, 30, stdin);
    c.nom[strlen(c.nom)-1] = '\0';
    
    printf("Prenom: ");
    fgets(c.prenom, 30, stdin);
    c.prenom[strlen(c.prenom)-1] = '\0';
    
    printf("Solde: ");
    scanf("%f", &c.solde);
    
    f->fin = (f->fin + 1) % MAX;
    f->clients[f->fin] = c;
    f->nb++;
    
    printf("Client ajoute.\n");
}


void servir(struct File *f) {
    if (vide(f)) {
        printf("File vide!\n");
        return;
    }
    
    struct Client c = f->clients[f->debut];
    
    printf("\n--- Client servi ---\n");
    printf("Compte: %d\n", c.compte);
    printf("Client: %s %s\n", c.prenom, c.nom);
    printf("Solde: %.2f €\n", c.solde);
    printf("-------------------\n");
    
    f->debut = (f->debut + 1) % MAX;
    f->nb--;
}


void afficher(struct File *f) {
    if (vide(f)) {
        printf("Aucun client.\n");
        return;
    }
    
    printf("\n--- Clients en attente (%d) ---\n", f->nb);
    
    int i = f->debut;
    for (int c = 0; c < f->nb; c++) {
        printf("%d. %s %s (Compte: %d) - %.2f €\n", 
               c+1, 
               f->clients[i].prenom, 
               f->clients[i].nom,
               f->clients[i].compte,
               f->clients[i].solde);
        i = (i + 1) % MAX;
    }
}

int main() {
    struct File banque;
    init(&banque);
    
    int choix;
    
    printf("=== BANQUE - Gestion Clients ===\n\n");
    
    do {
        printf("\n1. Ajouter client\n");
        printf("2. Servir client\n");
        printf("3. Afficher clients\n");
        printf("4. Quitter\n");
        printf("Choix: ");
        scanf("%d", &choix);
        
        if (choix == 1) ajouter(&banque);
        else if (choix == 2) servir(&banque);
        else if (choix == 3) afficher(&banque);
        
    } while (choix != 4);
    
    printf("Au revoir! Reste %d client(s) en attente.\n", banque.nb);
    
    return 0;
}