#include <stdio.h>
#include <string.h>

#define MAX 100


struct Pile {
    int sommet;            
    int elements[MAX];     
};


void init(struct Pile *p) {
    p->sommet = -1;  
}


void empiler(struct Pile *p, int valeur) {
    if (p->sommet < MAX - 1) {
        p->sommet++;
        p->elements[p->sommet] = valeur;
    }
}


int depiler(struct Pile *p) {
    if (p->sommet >= 0) {
        int val = p->elements[p->sommet];
        p->sommet--;
        return val;
    }
    return -1;  
}


void afficher(struct Pile p) {
    if (p.sommet == -1) {
        printf("Pile vide\n");
    } else {
        printf("Contenu (du haut vers le bas): ");
        for (int i = p.sommet; i >= 0; i--) {
            printf("%d ", p.elements[i]);
        }
        printf("\n");
    }
}


void inverser_pile(struct Pile *p) {
    struct Pile temp1, temp2;
    init(&temp1);
    init(&temp2);
    
    
    while (p->sommet >= 0) {
        empiler(&temp1, depiler(p));
    }
    

    while (temp1.sommet >= 0) {
        empiler(&temp2, depiler(&temp1));
    }
    
    
    while (temp2.sommet >= 0) {
        empiler(p, depiler(&temp2));
    }
}
int parentheses_ok(char *texte) {
    struct Pile p;
    init(&p);
    
    for (int i = 0; i < strlen(texte); i++) {
        char c = texte[i];
        
        if (c == '(' || c == '[' || c == '{') {
            empiler(&p, c);  
        }
        else if (c == ')') {
            if (depiler(&p) != '(') return 0;
        }
        else if (c == ']') {
            if (depiler(&p) != '[') return 0;
        }
        else if (c == '}') {
            if (depiler(&p) != '{') return 0;
        }
    }
    
    return (p.sommet == -1);  
}


void decimal_binaire(int nombre) {
    struct Pile p;
    init(&p);
    
    if (nombre == 0) {
        printf("0");
        return;
    }
    

    while (nombre > 0) {
        empiler(&p, nombre % 2);
        nombre = nombre / 2;
    }
    

    while (p.sommet >= 0) {
        printf("%d", depiler(&p));
    }
}


void inverser_chaine(char *mot) {
    struct Pile p;
    init(&p);
    
    
    for (int i = 0; i < strlen(mot); i++) {
        empiler(&p, mot[i]);
    }
    

    for (int i = 0; p.sommet >= 0; i++) {
        mot[i] = depiler(&p);
    }
}


int html_ok(char *html) {
    struct Pile p;
    init(&p);
    
    for (int i = 0; i < strlen(html); i++) {
        if (html[i] == '<' && html[i+1] != '/') {
            
            empiler(&p, html[i+1]);
        }
        else if (html[i] == '<' && html[i+1] == '/') {
        
            if (depiler(&p) != html[i+2]) {
                return 0;
            }
        }
    }
    
    return (p.sommet == -1);
}


int main() {
    int choix;
    
    printf("=== PROGRAMME PILES - EXERCICE 2 ===\n\n");
    
    do {
        printf("\n--- MENU ---\n");
        printf("1. Inverser une pile\n");
        printf("2. Verifier parentheses\n");
        printf("3. Convertir en binaire\n");
        printf("4. Inverser un mot\n");
        printf("5. Verifier HTML\n");
        printf("6. Quitter\n");
        printf("Votre choix: ");
        scanf("%d", &choix);
        
        if (choix == 1) {
            
            struct Pile ma_pile;
            init(&ma_pile);
            
        
            empiler(&ma_pile, 10);
            empiler(&ma_pile, 20);
            empiler(&ma_pile, 30);
            
            printf("Avant inversion: ");
            afficher(ma_pile);
            
            inverser_pile(&ma_pile);
            
            printf("Apres inversion: ");
            afficher(ma_pile);
        }
        
        else if (choix == 2) {
        
            char expression[100];
            printf("Entrez une expression: ");
            scanf("%s", expression);
            
            if (parentheses_ok(expression)) {
                printf("OK: parentheses equilibrees\n");
            } else {
                printf("ERREUR: parentheses non equilibrees\n");
            }
        }
        
        else if (choix == 3) {
        
            int nombre;
            printf("Entrez un nombre: ");
            scanf("%d", &nombre);
            
            printf("%d en binaire = ", nombre);
            decimal_binaire(nombre);
            printf("\n");
        }
        
        else if (choix == 4) {
            
            char mot[100];
            printf("Entrez un mot: ");
            scanf("%s", mot);
            
            printf("Original: %s\n", mot);
            inverser_chaine(mot);
            printf("Inverse : %s\n", mot);
        }
        
        else if (choix == 5) {
            
            char html[100];
            printf("Entrez code HTML simple (ex: <div>texte</div>): ");
            scanf("%s", html);
            
            if (html_ok(html)) {
                printf("OK: HTML correct\n");
            } else {
                printf("ERREUR: HTML incorrect\n");
            }
        }
        
        else if (choix == 6) {
            printf("Au revoir!\n");
        }
        
        else {
            printf("Choix invalide!\n");
        }
        
    } while (choix != 6);
    
    return 0;
}