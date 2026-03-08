#include "prot.h"

Client clients[MAX_CLIENT];
int nombreClients = 0;

int main() {
    FILE *fichier = fopen("donnees.txt", "r");
    if (fichier != NULL) {
        fscanf(fichier, "%d", &nombreClients);
        int i;
        for (i = 0; i < nombreClients; i++) {
            fscanf(fichier, "%s %d %s %f %f",
                    clients[i].nom,
                    &clients[i].numeroCompte,
                    clients[i].derniereOperation,
                    &clients[i].ancienSolde,
                    &clients[i].nouveauSolde);
        }
        fclose(fichier);
    }

    int choix;
    char nomClient1[50];
    char nomClient2[50];
    float montant;
    int numeroCompte1;
    int numeroCompte2;

    printf("\n");
    printf("\033[36mBienvenue sur la plateforme de gestion de la banque Trust !\nVeuillez entrer le numéro de l'option souhaitée pour continuer.\n\033[0m");
    do {
        printf("\033[31m------------------------------------------\033[0m");
        printf("\n");
        printf("\n Menu:\n");
        printf("\n");
        printf("1. Ajouter un client\n");
        printf("2. Afficher les informations d'un client par son nom\n");
        printf("3. Effectuer un virement\n");
        printf("4. Effectuer un retrait\n");
        printf("5. Effectuer un dépôt\n");
        printf("6. Afficher les clients ayant un solde négatif\n");
        printf("7. Quitter\n");
        printf("\n");
        printf("\033[35mChoix: \033[0m");
        if (scanf("%d", &choix) != 1) {
            // Si scanf ne parvient pas à lire un entier, vider le tampon d'entrée
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {} // Vide le tampon d'entrée
            printf("\033[31m\nEntrée invalide. Veuillez entrer un nombre.\033[0m\n");
            continue; // Recommence la boucle
        }
        printf("\n");

        switch (choix) {
            case 1:
                ajouterClient();
                enregistrerDonnees();
                break;
            case 2:
                printf("Nom du client: ");
                scanf("%s", nomClient1);
                int numeroCompte;
                printf("Numéro de compte: ");
                if (scanf("%d", &numeroCompte) != 1) {
                    // Si scanf ne parvient pas à lire un entier, vider le tampon d'entrée
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF) {} // Vide le tampon d'entrée
                    printf("\033[31m\nEntrée invalide. Veuillez entrer un nombre.\033[0m\n");
                    continue; // Recommence la boucle
                }
                afficherClientParNom(nomClient1, numeroCompte);
                enregistrerDonnees();
                break;
            case 3:
                printf("Nom du client source: ");
                scanf("%s", nomClient1);
                printf("Numéro de compte du client source: ");
                if (scanf("%d", &numeroCompte1) != 1) {
                    // Si scanf ne parvient pas à lire un entier, vider le tampon d'entrée
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF) {} // Vide le tampon d'entrée
                    printf("\033[31m\nEntrée invalide. Veuillez entrer un nombre.\033[0m\n");
                    continue; // Recommence la boucle
                }
                printf("\n");
                printf("Nom du client destinataire: ");
                scanf("%s", nomClient2);
                printf("Numéro de compte du client destinataire: ");
                if (scanf("%d", &numeroCompte2) != 1) {
                    // Si scanf ne parvient pas à lire un entier, vider le tampon d'entrée
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF) {} // Vide le tampon d'entrée
                    printf("\033[31m\nEntrée invalide. Veuillez entrer un nombre.\033[0m\n");
                    continue; // Recommence la boucle
                }
                printf("\n");
                printf("Montant à transférer: ");
                scanf("%f", &montant);
                effectuerVirement(nomClient1, nomClient2, numeroCompte1, numeroCompte2, montant);
                enregistrerDonnees();
                break;
            case 4:
                printf("Nom du client pour le retrait: ");
                scanf("%s", nomClient1);  
                printf("Veuillez confirmer votre numéro de compte pour le retrait: ");
                scanf("%d", &numeroCompte1);
                printf("\n");
                printf("Montant du retrait: ");
                if (scanf("%f", &montant) != 1) {
                    // Si scanf ne parvient pas à lire un flottant, vider le tampon d'entrée
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF) {} // Vide le tampon d'entrée
                    printf("\033[31m\nEntrée invalide. Veuillez entrer un nombre.\033[0m\n");
                    continue; // Recommence la boucle
                }
                effectuerRetrait(nomClient1, numeroCompte1, montant);
                enregistrerDonnees();
                break;
            case 5:  
                printf("Nom du client pour le dépôt: ");
                scanf("%s", nomClient1);
                printf("Veuillez confirmer votre numéro de compte pour le dépôt: ");
                scanf("%d", &numeroCompte1);
                printf("\n");
                printf("Montant du dépôt: ");
                if (scanf("%f", &montant) != 1) {
                    // Si scanf ne parvient pas à lire un flottant, vider le tampon d'entrée
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF) {} // Vide le tampon d'entrée
                    printf("\033[31m\nEntrée invalide. Veuillez entrer un nombre.\033[0m\n");
                    continue; // Recommence la boucle
                }
                effectuerDepot(nomClient1, numeroCompte1, montant);
                enregistrerDonnees();
                break;
            case 6:
                afficherClientsSoldeNegatif();
                enregistrerDonnees();
                break;
            case 7:
                enregistrerDonnees();
                printf("\033[36mA bientôt avec Trust !\033[0m\n");
                break;
            default:
                printf("\033[31mVeuillez faire l'un des 7 choix.\033[0m\n");
                continue;
        }
    } while (choix != 7);

    return 0;
}