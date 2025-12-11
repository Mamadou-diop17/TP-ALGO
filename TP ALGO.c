//Exercice1.c 

#include<stdio.h>
#include<stdlib.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int sommet;
} Pile;

void initPile(Pile *p) {
    p->sommet = -1;
}

int estVide(Pile *p) {
    return p->sommet == -1;
}

int estPleine(Pile *p) {
    return p->sommet == MAX - 1;
}

void empiler(Pile *p, int valeur) {
    if (!estPleine(p)) {
        p->data[++(p->sommet)] = valeur;
    } else {
        printf("Pile pleine!\n");
    }
}

int depiler(Pile *p) {
    if (!estVide(p)) {
        return p->data[(p->sommet)--];
    } else {
        printf("Pile vide!\n");
        return -1; 
    }
}

void afficherPile(Pile *p) {
    if (estVide(p)) {
        printf("Pile vide!\n");
        return;
    }
    printf("Contenu de la pile: ");
    for (int i = p->sommet; i >= 0; i--) {
        printf("%d ", p->data[i]);
    }
    printf("\n");
}

int main() {
    Pile p;
    initPile(&p);
    
    do {
        int choix, valeur;
        printf("1. Empiler\n2. Depiler\n3. Afficher\n4. Quitter\n");
        printf("Choisissez une option: ");
        scanf("%d", &choix);
        
        switch (choix) {
            case 1:
                printf("Entrez une valeur a empiler: ");
                scanf("%d", &valeur);
                empiler(&p, valeur);
                break;
            case 2:
                valeur = depiler(&p);
                if (valeur != -1) {
                    printf("Valeur depilee: %d\n", valeur);
                }
                break;
            case 3:
                afficherPile(&p);
                break;
            case 4:
                printf("Quitter le programme.\n");
                break;
            default:
                printf("Option invalide!\n");
        }
    } while (choix != 4);

    return 0;
}


//Exercice2.c

#include<stdio.h>
#include<stdlib.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int début;
    int fin;
} File;

void initFile(File *f) {
    f->début = 0;
    f->fin = 0;
}

int estVide(File *f) {
    return f->début == f->fin;
}

int estPleine(File *f) {
    return (f->fin + 1) % MAX == f->début;
}

void enfiler(File *f, int valeur) {
    if (!estPleine(f)) {
        f->data[f->fin] = valeur;
        f->fin = (f->fin + 1) % MAX;
    } else {
        printf("File pleine!\n");
    }
}

int defiler(File *f) {
    if (!estVide(f)) {
        int valeur = f->data[f->début];
        f->début = (f->début + 1) % MAX;
        return valeur;
    } else {
        printf("File vide!\n");
        return -1; 
    }
}


void afficherFile(File *f) {
    if (estVide(f)) {
        printf("File vide!\n");
        return;
    }
    printf("Contenu de la file: ");
    int i = f->début;
    while (i != f->fin) {
        printf("%d ", f->data[i]);
        i = (i + 1) % MAX;
    }
    printf("\n");
}

int main() {
    File f;
    initFile(&f);
    
    do {
        int choix, valeur;
        printf("1. Enfiler\n2. Defiler\n3. Afficher\n4. Quitter\n");
        printf("Choisissez une option: ");
        scanf("%d", &choix);
        
        switch (choix) {
            case 1:
                printf("Entrez une valeur à enfiler: ");
                scanf("%d", &valeur);
                enfiler(&f, valeur);
                break;
            case 2:
                valeur = defiler(&f);
                if (valeur != -1) {
                    printf("Valeur défilée: %d\n", valeur);
                }
                break;
            case 3:
                afficherFile(&f);
                break;
            case 4:
                printf("Quitter le programme.\n");
                exit(0);
            default:
                printf("Option invalide!\n");
        }
    } while (1);
    
    return 0;
}


//Exercice5.c
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

typedef struct {
    int num_compte;
    char nom_titulaire[50];
    char prenom_titulaire[50];
    float solde;
} Cient;

typedef struct {
    int data[MAX];
    int début;
    int fin;
} File;

void initFile(File *f) {
    f->début = 0;
    f->fin = 0;
}

int estVide(File *f) {
    return f->début == f->fin;
}

int ajouterClient(File *f, Cient clients[], int *taille) {
    if ((f->fin + 1) % MAX == f->début) {
        printf("File pleine! Impossible d'ajouter un client.\n");
        return 0;
    }
    
    Cient nouveauClient;
    printf("Entrez le numéro de compte: ");
    scanf("%d", &nouveauClient.num_compte);
    printf("Entrez le nom du titulaire: ");
    scanf("%s", nouveauClient.nom_titulaire);
    printf("Entrez le prénom du titulaire: ");
    scanf("%s", nouveauClient.prenom_titulaire);
    printf("Entrez le solde initial: ");
    scanf("%f", &nouveauClient.solde);
    
    clients[f->fin] = nouveauClient;
    f->fin = (f->fin + 1) % MAX;
    (*taille)++;
    
    printf("Client ajouté avec succès!\n");
    return 1;
}

int servirClient(File *f, Cient clients[], int *taille) {
    if (estVide(f)) {
        printf("File vide! Aucun client à servir.\n");
        return 0;
    }
    
    Cient clientServi = clients[f->début];
    printf("Client servi:\n");
    printf("Numéro de compte: %d\n", clientServi.num_compte);
    printf("Nom: %s\n", clientServi.nom_titulaire);
    printf("Prénom: %s\n", clientServi.prenom_titulaire);
    printf("Solde: %.2f\n", clientServi.solde);
    
    f->début = (f->début + 1) % MAX;
    (*taille)--;
    
    return 1;
}

void afficherFile(File *f, Cient clients[]) {
    if (estVide(f)) {
        printf("File vide!\n");
        return;
    }
    printf("Clients en attente:\n");
    int i = f->début;
    while (i != f->fin) {
        Cient c = clients[i];
        printf("Numéro de compte: %d, Nom: %s, Prénom: %s, Solde: %.2f\n", c.num_compte, c.nom_titulaire, c.prenom_titulaire, c.solde);
        i = (i + 1) % MAX;
    }
}

int main() {
    File f;
    Cient clients[MAX];
    int taille = 0;
    
    initFile(&f);
    
    int choix;
    do {
        printf("1. Ajouter un client\n2. Servir un client\n3. Afficher les clients en attente\n4. Quitter\n");
        printf("Choisissez une option: ");
        scanf("%d", &choix);
        
        switch (choix) {
            case 1:
                ajouterClient(&f, clients, &taille);
                break;
            case 2:
                servirClient(&f, clients, &taille);
                break;
            case 3:
                afficherFile(&f, clients);
                break;
            case 4:
                printf("Quitter le programme.\n");
                break;
            default:
                printf("Option invalide. Veuillez réessayer.\n");
        }
    } while (choix != 4);
    
    return 0;
} 




