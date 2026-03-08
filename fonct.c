#include "prot.h"


int clientExiste(const char nom[], int numeroCompte) {
    int i;
    for (i = 0; i < nombreClients; i++) {
        // Compare le nom du client avec celui du tableau ainsi que les numéros de compte.
        if (strcmp(clients[i].nom, nom) == 0 && clients[i].numeroCompte == numeroCompte) {
            return 1;  // Le client existe.
        }
    }
    return 0;  // Si le client n'existe pas.
}


void ajouterClient() {
    if (nombreClients >= MAX_CLIENT) { // vérification du nombre de client
        printf("\033[31mLe nombre maximal de clients a été atteint.\n\033[0m"); // Affichage du nombre de client max.
        return;
    }

    // variable et tableau temporaire afin de stocker le nom et numéro .
    char tempNom[50];
    int tempNumeroCompte;

    // Lit les infos du client.
    printf("Nom du client: ");
    scanf("%s", tempNom);
    printf("Numéro de compte: ");
    if (scanf("%d", &tempNumeroCompte) != 1) {
        // Si scanf ne parvient pas à lire un entier, vider le tampon d'entrée
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {} // Vide le tampon d'entrée
        printf("\033[31m\nEntrée invalide. Veuillez entrer un nombre.\033[0m\n");
        return;
    }
    printf("\n");

    if (clientExiste(tempNom, tempNumeroCompte)) { // Vérifie si le client existe déjà
        printf("\033[31mUn client avec le même nom et numéro de compte existe déjà.\n\033[0m");
        return;
    }

    // Copie les informations temporaires dans le tableau des client.
    strcpy(clients[nombreClients].nom, tempNom);
    clients[nombreClients].numeroCompte = tempNumeroCompte;

    // Demande les infos : dernière operation, ancien solde, nouveau solde.
    memcpy(clients[nombreClients].derniereOperation, "Creation de compte", strlen("Creation de compte"));
    printf("Solde du client: ");
    float solde;
    if (scanf("%f", &solde) != 1) {
        // Si scanf ne parvient pas à lire un flottant, vider le tampon d'entrée
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {} // Vide le tampon d'entrée
        printf("\033[31m\nEntrée invalide. Veuillez entrer un nombre.\033[0m\n");
        return;
    }
    clients[nombreClients].ancienSolde = solde;
    clients[nombreClients].nouveauSolde = solde;
    printf("\n");

    nombreClients++; // Incrémentation du nbr de client après l'ajout d'un nouveau client.
    printf("\033[32mClient ajouté avec succès !\n\033[0m");
}


void afficherClientParNom(char nom[], int numeroCompte) { // Affiche les infos d'un client par rapport a son nom et numéro.
    int i;

    for (i = 0; i < nombreClients; i++) {
        //Compare le nom et numéro de client passé en argument avec ceux du tableau.
        if (strcmp(clients[i].nom, nom) == 0 && clients[i].numeroCompte == numeroCompte) {
            printf("\n");
            //Si le client est retrouver, afficher ses informations.
            printf("Nom: %s\n", clients[i].nom);
            printf("Numéro de compte: %d\n", clients[i].numeroCompte);
            printf("Dernière opération: %s\n", clients[i].derniereOperation);
            printf("Ancien solde: %.2f\n", clients[i].ancienSolde);
            printf("Nouveau solde: %.2f\n", clients[i].nouveauSolde);
            return;
        }
    }
    //Si aucun client est retrouvé, message d'erreur.
    printf("\n");
    printf("\033[31mAucun client trouvé avec ce nom.\n\033[0m");
}

void effectuerVirement(char nom1[], char nom2[], int numeroCompte1, int numeroCompte2, float montant) {
    int i, j;

    // Vérification que le montant ne soit pas négatif.
    if (montant < 0) {
        printf("\n");
        printf("\033[31mLe montant du virement ne peut pas être négatif.\n\033[0m");
        return; // Quitte si montant négatif.
    }

    // Boucle pour toruver le client expediteur.
    for (i = 0; i < nombreClients; i++) {
        if (strcmp(clients[i].nom, nom1) == 0 && clients[i].numeroCompte == numeroCompte1) {
            //Boucle pou trouver le client destinataire.
            for (j = 0; j < nombreClients; j++) {
                if (strcmp(clients[j].nom, nom2) == 0 && clients[j].numeroCompte == numeroCompte2) {

                    clients[i].ancienSolde = clients[i].nouveauSolde; // Sauvegarde de l'ancien solde pour l'expéditeur
                    clients[j].ancienSolde = clients[j].nouveauSolde; // Sauvegarde de l'ancien solde pour destinataire.
                    clients[i].nouveauSolde -= montant; // Deduction du montant du solde de l'expediteur.
                    clients[j].nouveauSolde += montant; // Ajout du montant au solde du destinataire.
                    strcpy(clients[i].derniereOperation, "virement"); // Enregistrement comme virement.
                    printf("\n");
                    printf("\033[32mVirement effectué avec succès !\n\033[0m");
                    return; // Quitte avec du succès.
                }
            }
            printf("\n");
            printf("\033[31mClient destinataire non trouvé.\n\033[0m");
            return;
        }
    }
    printf("\n");
    printf("\033[31mClient expéditeur non trouvé.\n\033[0m"); //Si client non trouvé.
}


void effectuerRetrait(char nom[], int numeroCompte, float montant) {
    int i;
    if (montant < 0) { //Vérification si le montant est négatif
        printf("\n");
        printf("\033[31mLe montant du retrait ne peut pas être négatif.\n\033[0m");
        return;
    }
    for (i = 0; i < nombreClients; i++) {
        if (strcmp(clients[i].nom, nom) == 0 && clients[i].numeroCompte == numeroCompte) {
            // Vérifie si le client a suffisamment de solde pour le retrait.
            if (clients[i].nouveauSolde >= montant) {
                clients[i].ancienSolde = clients[i].nouveauSolde; // Sauvegarde l'ancien solde avant le retrait.
                clients[i].nouveauSolde -= montant;
                strcpy(clients[i].derniereOperation, "retrait"); // Met a jour la dèrniere opération effectué.
                printf("\n");
                printf("\033[32mRetrait de %.2f effectué avec succès pour %s!\n\033[0m", montant, nom);
            } else {
                printf("\n");
                printf("\033[31mSolde insuffisant pour effectuer le retrait.\n\033[0m"); // Si solde insuffisant .
            }
            return;
        }
    }
    printf("\n");
    printf("\033[31mClient non trouvé.\n\033[0m");
}


void effectuerDepot(char nom[], int numeroCompte, float montant) {
    int i;

    // Vérifie si le montant du dépôt est positif.
    if (montant < 0) {
        printf("\n");
        printf("\033[31mLe montant du dépôt ne peut pas être négatif.\n\033[0m");
        return; // Message d'erreur si montant négatif

    }// Parcour la liste pour trouver le compte correspondant.
    for (i = 0; i < nombreClients; i++) {
        if (strcmp(clients[i].nom, nom) == 0 && clients[i].numeroCompte == numeroCompte) {
            clients[i].ancienSolde = clients[i].nouveauSolde; // Sauvegarde l'ancien solde avant dépot.
            clients[i].nouveauSolde += montant;  //Ajout le montant au solde actuel.
            strcpy(clients[i].derniereOperation, "depot"); // Mise a jour.

            printf("\n");
            printf("\033[32mDépôt de %.2f effectué avec succès pour %s !\n\033[0m", montant, nom);
            return;
        }
    }
    printf("\n");
    printf("\033[31mClient non trouvé.\n\033[0m");
}



void afficherClientsSoldeNegatif() {
    int i;
    for (i = 0; i < nombreClients; i++) {

        // Verifie que le solde est inferieur a 0.
        if (clients[i].nouveauSolde < 0) {

            //Affiche les informations du client ayant un solde négative.
            printf("Nom: %s\n", clients[i].nom);
            printf("Numéro de compte: %d\n", clients[i].numeroCompte);
            printf("Dernière opération: %s\n", clients[i].derniereOperation);
            printf("Ancien solde: %.2f\n", clients[i].ancienSolde);
            printf("Nouveau solde: %.2f\n", clients[i].nouveauSolde);
            printf("\n");
        }
    }
}

void enregistrerDonnees() { // Fct qui enregsitre les données des client dans un fichier txt.
    FILE *fichier = fopen("donnees.txt", "w+"); // ouvre le fichier "donnee.txt", avec w+ pour lire et erire 

    if (fichier == NULL) {
        // Message d'erreur si le fichier ne peut pas etre ouvert.
        printf("\033[31mImpossible de trouver le fichier.\n\033[0m");
        return; // Quitte si le fichier ne peut etre ouvert.
    }

    // Ecrit le nbr de client enregistré au début du fichier.
    fprintf(fichier, "%d\n", nombreClients);
    int i;
    for (i = 0; i < nombreClients; i++) { // Boucle qui enregistre toutes les données dans le fichier 
        // Ecrit les infos des client sur chaque ligne du fichier txt.
        fprintf(fichier, "%s %d %s %.2f %.2f\n",
                clients[i].nom,
                clients[i].numeroCompte,
                clients[i].derniereOperation,
                clients[i].ancienSolde,
                clients[i].nouveauSolde);
    }

    // Fermeture du fichier après enregistrement des données.
    fclose(fichier);
}