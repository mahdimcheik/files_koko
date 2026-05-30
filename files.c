#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define FILENAME "persons.txt"
#define MAX_PERSONS 100

typedef struct {
    char nom[20];
    int age;
} Person;

// Fonction pour lire le fichier et convertir en tableau de personnes
int readPersonFile(Person persons[]) {
    FILE *file = fopen(FILENAME, "r");
    
    int count = 0;
    char line[100]; // la ligne ``a lire du fichier
    
    while (fgets(line, sizeof(line), file) && count < MAX_PERSONS) {
        // Analyser la ligne au format "nom,age"
        char *comma = strchr(line, ',');

        
        if (comma != NULL) {
            // Extraire le nom
            int nom_len = comma - line;
            strncpy(persons[count].nom, line, nom_len);
            persons[count].nom[nom_len] = '\0';
            
            // Extraire l'âge
            persons[count].age = atoi(comma + 1);
            
            count++;
        }
    }
    
    fclose(file);
    return count;
}

// Fonction pour ajouter une personne au fichier en conservant le tri
void addPersonToFile() {
    Person persons[MAX_PERSONS];
    Person newPerson;
    
    // Saisir les données
    printf("Nom : ");
    fgets(newPerson.nom, 20, stdin);
    newPerson.nom[strcspn(newPerson.nom, "\n")] = '\0';
    
    printf("Âge : ");
    scanf("%d", &newPerson.age);
    getchar();  // Nettoyer le buffer
    
    int count = readPersonFile(persons);
    
    // Ajouter la nouvelle personne
    if (count < MAX_PERSONS) {
        strcpy(persons[count].nom, newPerson.nom);
        persons[count].age = newPerson.age;
        count++;
    } else {
        printf("Erreur : tableau plein, impossible d'ajouter.\n");
        return;
    }
    
    // Trier par âge 
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (persons[j].age > persons[j + 1].age) {
                Person temp = persons[j];
                persons[j] = persons[j + 1];
                persons[j + 1] = temp;
            }
        }
    }
    
    // Réécrire le fichier
    FILE *file = fopen(FILENAME, "w");
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d\n", persons[i].nom, persons[i].age);
    }
    fclose(file);
    
    printf("✓ %s (%d ans) ajouté(e) et fichier mis à jour.\n", newPerson.nom, newPerson.age);
}

// Fonction pour créer le fichier et y ajouter des données
void createPersonFile() {
    Person persons[MAX_PERSONS];
    int count = 0;
    
    printf("Saisie des données des personnes\n");
    printf("(Entrez un nom vide pour terminer)\n\n");
    
    // Étape 1 : Remplir le tableau avec les données
    while (count < MAX_PERSONS) {
        printf("Nom : ");
        fgets(persons[count].nom, 20, stdin);
        
        // Supprimer le caractère de nouvelle ligne
        persons[count].nom[strcspn(persons[count].nom, "\n")] = '\0';
        
        // Vérifier si le nom est vide (condition d'arrêt)
        if (strlen(persons[count].nom) == 0) {
            printf("Saisie terminée.\n");
            break;
        }
        
        printf("Âge : ");
        scanf("%d", &persons[count].age);
        getchar();  // Nettoyer le buffer après scanf
        
        count++;
    }

    // etape 2 : trier  par age
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (persons[j].age > persons[j + 1].age) {
                Person temp = persons[j];
                persons[j] = persons[j + 1];
                persons[j + 1] = temp;
            }
        }
    }
    
    // Étape 3 : Sauvegarder toutes les données dans le fichier
    FILE *file = fopen(FILENAME, "w");
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d\n", persons[i].nom, persons[i].age);
    }
    
    fclose(file);
    printf("✓ %d personne(s) sauvegardée(s) dans '%s'.\n", count, FILENAME);
}

int main() {
    // exercice 1 : créer le fichier et y ajouter des données
    // createPersonFile();

    // exercice 2 : lire les données du fichier et y ajouter une nouvelle personne
    addPersonToFile();
    return 0;
}
