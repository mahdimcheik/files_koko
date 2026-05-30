#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define FILENAME "persons.txt"
#define MAX_PERSONS 100

typedef struct {
    char nom[20];
    int age;
} Person;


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
    createPersonFile();
    return 0;
}
