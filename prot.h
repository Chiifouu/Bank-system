#ifndef PROT_H
#define PROT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIENT 100

typedef struct Client {
    char nom[50];
    int numeroCompte;
    char derniereOperation[25];
    float ancienSolde; 
    float nouveauSolde; 
} Client;

extern Client clients[MAX_CLIENT];
extern int nombreClients;   


int clientExiste(const char nom[], int numeroCompte);
void ajouterClient();
void afficherClientParNom(char nom[], int numeroCompte);
void effectuerVirement(char nom1[], char nom2[], int numeroCompte1, int numeroCompte2, float montant);
void effectuerRetrait(char nom[], int numeroCompte, float montant);
void effectuerDepot(char nom[], int numeroCompte, float montant);
void afficherClientsSoldeNegatif();
void enregistrerDonnees();

#endif