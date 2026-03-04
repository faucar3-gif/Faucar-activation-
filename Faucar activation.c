#include <stdio.h>
#include <string.h>

const char *annuaire[5] = {
    "0161013119",
    "0155468880",
    "0161443731",
    "0140602123",
    "0140203010"
};

float solde = 50000.0;
int pinCorrect = 1234;

int estNumeroValide(char num[]) {
    for(int i = 0; i < 5; i++) {
        if(strcmp(num, annuaire[i]) == 0) {
            return 1;
        }
    }
    return 0;
}
int verifierPIN() {
    int tentative = 0, pin;
    while(tentative < 3) {
        printf("Code PIN : ");
        scanf("%d", &pin);

        if(pin == pinCorrect)
            return 1;

        printf("code pin invalide\n");
        tentative++;
    }
    printf("Nombre maximum de tentatives atteint.\n");
    return 0;
}

void gestionForfait() {

    int choixPrincipal, choixType, choixForfait;
    char numero[20];
    float prix = 0;

    printf("1 Recharger mon compte\n2 Recharger un abonne\n0 Retour\nChoix : ");
    scanf("%d", &choixPrincipal);

    if (choixPrincipal == 0) return;

    if (choixPrincipal == 1 || choixPrincipal == 2) {

        printf("1 Forfait journalier\n0 Retour\nChoix : ");
        scanf("%d", &choixType);

        if (choixType == 0) return;

        if (choixType == 1) {

            printf("1: 238Mo/24h/100F\n");
            printf("2: 357Mo/24h/150F\n");
            printf("3: 1024Mo/3j/500F\n");
            printf("Choix : ");
            scanf("%d", &choixForfait);

            if (choixForfait == 1) prix = 100;
            else if (choixForfait == 2) prix = 150;
            else if (choixForfait == 3) prix = 500;
            else {
                printf("Choix invalide\n");
                return;
            }

            printf("Numero : ");
            scanf("%s", numero);

            if (!estNumeroValide(numero)) {
                printf("numero invalide\n");
                return;
            }

            if (!verifierPIN()) return;

            if (prix > solde) {
                printf("Solde insuffisant\n");
                return;
            }

            solde -= prix;
            printf("Forfait choisi active avec succes\n");
            printf("Solde restant : %.2f\n", solde);
        }
    }
}

void gestionCredit() {

    char numero[20];
    float montant;

    printf("Numero : ");
    scanf("%s", numero);

    if (!estNumeroValide(numero)) {
        printf("numero invalide\n");
        return;
    }

    printf("Montant : ");
    scanf("%f", &montant);

    if (!verifierPIN()) return;

    if (montant > solde) {
        printf("Solde insuffisant\n");
        return;
    }

    solde -= montant;
    printf("Achat de credit effectue avec succes\n");
    printf("Solde restant : %.2f\n", solde);
}

void gestionDepotRetrait() {

    int choix;
    char numero[20];
    float montant;

    printf("1 Depot\n2 Retrait\nChoix : ");
    scanf("%d", &choix);

    if (choix == 1) {

        printf("Numero : ");
        scanf("%s", numero);

        if (!estNumeroValide(numero)) {
            printf("numero invalide\n");
            return;
        }

        printf("Montant : ");
        scanf("%f", &montant);

        if (!verifierPIN()) return;

        solde += montant;
        printf("Depot effectue avec succes\n");
        printf("Solde actuel : %.2f\n", solde);
    }

    else if (choix == 2) {

        printf("Montant a retirer : ");
        scanf("%f", &montant);

        if (!verifierPIN()) return;

        if (montant > solde) {
            printf("Solde insuffisant\n");
            return;
        }

        solde -= montant;
        printf("Retrait confirme avec succes\n");
        printf("Solde restant : %.2f\n", solde);
    }
}

void consulterSolde() {
    if (verifierPIN()) {
        printf("Solde actuel : %.2f\n", solde);
    }
}

int main() {

    int choixOp, choixMenu, choixCF;
    char ussd[15];

    printf("=== BIENVENUE DANS LE SYSTEME D'ACTIVATION ===\n");
    printf("1 Service MOOV\n2 Service MTN\nChoix : ");
    scanf("%d", &choixOp);

   //MOOV //
    if (choixOp == 1) {

        printf("Saisissez le code USSD : ");
        scanf("%s", ussd);

        if (strcmp(ussd, "*855#") != 0) {
            printf("Code USSD incorrect.\n");
            return 0;
        }

        printf("\n1 Transfert\n2 Depot/Retrait\n3 Credit/Forfait\n4 Solde\n5 Momo pay\nChoix : ");
        scanf("%d", &choixMenu);

        if (choixMenu == 2)
            gestionDepotRetrait();

        else if (choixMenu == 3) {
            printf("1 Credit\n2 Forfait\nChoix : ");
            scanf("%d", &choixCF);

            if (choixCF == 1)
                gestionCredit();
            else if (choixCF == 2)
                gestionForfait();
        }

        else if (choixMenu == 4)
            consulterSolde();

        else
            printf("Option non disponible\n");
    }

    else if (choixOp == 2) {

        printf("Saisissez le code USSD : ");
        scanf("%s", ussd);

        if (strcmp(ussd, "*880#") != 0) {
            printf("Code USSD incorrect.\n");
            return 0;
        }

        printf("\n1 Transfert\n2 Momo pay\n3 Depot/Retrait\n4 Credit/Forfait\n5 Solde\nChoix : ");
        scanf("%d", &choixMenu);

        if (choixMenu == 3)
            gestionDepotRetrait();

        else if (choixMenu == 4) {
            printf("1 Credit\n2 Forfait\nChoix : ");
            scanf("%d", &choixCF);

            if (choixCF == 1)
                gestionCredit();
            else if (choixCF == 2)
                gestionForfait();
        }

        else if (choixMenu == 5)
            consulterSolde();

        else
            printf("Option non disponible\n");
    }

    return 0;
}
