#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure pour Auteur
typedef struct {
    int Code;
    char Nom[50];
} Auteur;

// Structure pour Livres
typedef struct {
    int Code;
    char Titre[50];
    char Sujet[50];
    int Copies;
    int Auteur;
} Livre;

// Fonction pour créer un fichier contenant tous les auteurs d'un tableau
void CREER_FICHIER_AUTEURS(Auteur *tabAuteurs, int nbAuteurs) {
    FILE *fichier = fopen("auteurs.bin", "wb");
        
    for (int i = 0; i < nbAuteurs; i++) {
        fwrite(&tabAuteurs[i], sizeof(Auteur), 1, fichier);
    }
    
    fclose(fichier);
    printf("Fichier auteurs.bin créé avec succès (%d auteurs enregistrés)\n", nbAuteurs);
}

// Fonction pour créer un fichier contenant tous les livres d'un tableau
void CREER_FICHIER_LIVRES(Livre *tabLivres, int nbLivres) {
    FILE *fichier = fopen("livres.bin", "wb");

    for (int i = 0; i < nbLivres; i++) {
        fwrite(&tabLivres[i], sizeof(Livre), 1, fichier);
    }
    
    fclose(fichier);
    printf("Fichier livres.bin créé avec succès (%d livres enregistrés)\n", nbLivres);
}

// Fonction pour ajouter un auteur dans le fichier binaire
void AJOUT_AUTEUR(Auteur auteur) {
    FILE *fichier = fopen("auteurs.bin", "ab");
    
    fwrite(&auteur, sizeof(Auteur), 1, fichier);
    fclose(fichier);
    printf("Auteur enregistré avec succès dans auteurs.bin (format binaire)\n");
}

// Fonction pour lire les auteurs depuis le fichier binaire
void lireAuteurs() {
    FILE *fichier = fopen("auteurs.bin", "rb");
    Auteur auteur;
    
    printf("\n Auteurs enregistrés \n");
    while (fread(&auteur, sizeof(Auteur), 1, fichier)) {
        printf("Code: %d | Nom: %s\n", auteur.Code, auteur.Nom);
    }
    fclose(fichier);
}

// Fonction pour ajouter un livre dans le fichier binaire
void AJOUT_LIVRE(Livre livre) {
    FILE *fichier = fopen("livres.bin", "ab");
    
    fwrite(&livre, sizeof(Livre), 1, fichier);
    fclose(fichier);
    printf("Livre enregistré avec succès dans livres.bin (format binaire)\n");
}

// Fonction pour lire les livres depuis le fichier binaire
void lireLivres() {
    FILE *fichier = fopen("livres.bin", "rb");
    Livre livre;
    
    printf("\n Livres enregistrés \n");
    while (fread(&livre, sizeof(Livre), 1, fichier)) {
        printf("Code: %d | Titre: %s | Sujet: %s | Copies: %d | ID Auteur: %d\n",
               livre.Code, livre.Titre, livre.Sujet, livre.Copies, livre.Auteur);
    }
    fclose(fichier);
}

// Fonction pour retourner les infos d'un auteur par son code
void AUTEUR(int code) {
    FILE *fichier = fopen("auteurs.bin", "rb");
    Auteur auteur;
    
    while (fread(&auteur, sizeof(Auteur), 1, fichier)) {
        if (auteur.Code == code) {
            fclose(fichier);
            printf("Auteur trouvé: Code: %d | Nom: %s\n", auteur.Code, auteur.Nom);
            return;
        }
    }
    
    fclose(fichier);
    printf("Auteur avec le code %d non trouvé\n", code);
}

// Fonction pour retourner les infos d'un livre par son code
void LIVRE(int code) {
    FILE *fichier = fopen("livres.bin", "rb");
    Livre livre;
    
    while (fread(&livre, sizeof(Livre), 1, fichier)) {
        if (livre.Code == code) {
            fclose(fichier);
            printf("Livre trouvé: Code: %d | Titre: %s | Sujet: %s | Copies: %d | ID Auteur: %d\n",
                   livre.Code, livre.Titre, livre.Sujet, livre.Copies, livre.Auteur);
            return;
        }
    }
    
    fclose(fichier);
    printf("Livre avec le code %d non trouvé\n", code);
}

// Fonction pour emprunter un livre
void EMPRUNTE(int codeLivre) {
    FILE *fichier = fopen("livres.bin", "r+b");
    Livre livre;
    int trouve = 0;

    while (fread(&livre, sizeof(Livre), 1, fichier)) {
        if (livre.Code == codeLivre) {
            trouve = 1;
            
            // Vérifier si des copies sont disponibles
            if (livre.Copies > 0) {
                // Décrémenter les copies
                livre.Copies--;
                
                // Rembobiner le fichier et écrire la structure modifiée
                fseek(fichier, -sizeof(Livre), SEEK_CUR);
                fwrite(&livre, sizeof(Livre), 1, fichier);
                
                printf("\n Emprunt approuvé!\n");
                printf("Livre: %s\n", livre.Titre);
                printf("Copies restantes: %d\n", livre.Copies);
            } else {
                printf("\n Emprunt REFUSÉ!\n");
                printf("Livre: %s\n", livre.Titre);
                printf("Aucune copie disponible (Copies restantes: 0)\n");
            }
            
            fclose(fichier);
            return;
        }
    }
    
    if (!trouve) {
        printf("Erreur: Livre avec le code %d non trouvé\n", codeLivre);
    }
    
    fclose(fichier);
}

int main() {
    // Tableau d'auteurs
    Auteur tabAuteurs[3];
    tabAuteurs[0].Code = 1;
    strcpy(tabAuteurs[0].Nom, "Victor Hugo");
    
    tabAuteurs[1].Code = 2;
    strcpy(tabAuteurs[1].Nom, "Alexandre Dumas");
    
    tabAuteurs[2].Code = 3;
    strcpy(tabAuteurs[2].Nom, "Émile Zola");
    
    // Tableau de livres
    Livre tabLivres[4];
    
    tabLivres[0].Code = 100;
    strcpy(tabLivres[0].Titre, "Les Miserables");
    strcpy(tabLivres[0].Sujet, "Roman historique");
    tabLivres[0].Copies = 5;
    tabLivres[0].Auteur = 1;
    
    tabLivres[1].Code = 101;
    strcpy(tabLivres[1].Titre, "Le Comte de Monte-Cristo");
    strcpy(tabLivres[1].Sujet, "Roman d'aventure");
    tabLivres[1].Copies = 3;
    tabLivres[1].Auteur = 2;
    
    tabLivres[2].Code = 102;
    strcpy(tabLivres[2].Titre, "Les Trois Mousquetaires");
    strcpy(tabLivres[2].Sujet, "Roman d'aventure");
    tabLivres[2].Copies = 4;
    tabLivres[2].Auteur = 2;
    
    tabLivres[3].Code = 103;
    strcpy(tabLivres[3].Titre, "Germinal");
    strcpy(tabLivres[3].Sujet, "Roman social");
    tabLivres[3].Copies = 2;
    tabLivres[3].Auteur = 3;
    
    // Affichage du nombre d'éléments
    printf("=== Bibliothèque ===\n");
    printf("Nombre d'auteurs: %d\n", 3);
    printf("Nombre de livres: %d\n\n", 4);
    
    // Créer les fichiers binaires à partir des tableaux
    printf("--- Création des fichiers binaires ---\n");
    CREER_FICHIER_AUTEURS(tabAuteurs, 3);
    CREER_FICHIER_LIVRES(tabLivres, 4);
    
    // Lecture depuis les fichiers binaires
    printf("\n--- Lecture des fichiers binaires ---\n");
    lireAuteurs();
    lireLivres();
    
    // Recherche d'auteur par code
    printf("\n--- Recherche d'auteur par code ---\n");
    AUTEUR(1);
    
    // Recherche de livre par code
    printf("\n--- Recherche de livre par code ---\n");
    LIVRE(100);
    
    // Test d'emprunt de livre
    printf("\n--- Test d'emprunt de livre ---\n");
    EMPRUNTE(100);
    EMPRUNTE(101);
    EMPRUNTE(101);
    EMPRUNTE(101);
    EMPRUNTE(101);  // Tentative d'emprunt quand il n'y a plus de copies
    
    // Affichage final des livres
    printf("\n--- État final des livres ---\n");
    lireLivres();
    
    return 0;
}
