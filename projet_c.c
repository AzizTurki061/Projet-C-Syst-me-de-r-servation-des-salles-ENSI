#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_RESERVATIONS 100
#define MAX_SALLES 20
#define MAX_NAME 50
#define MAX_DATE 20

// Structure pour une salle
typedef struct {
    int id;
    char nom[MAX_NAME];
    int capacite;
    int disponible;
} Salle;

// Structure pour une réservation
typedef struct {
    int id;
    char nom_client[MAX_NAME];
    int salle_id;
    char date[MAX_DATE];
    char heure_debut[10];
    char heure_fin[10];
    int statut; // 0: annulée, 1: confirmée
} Reservation;

// Variables globales
Reservation reservations[MAX_RESERVATIONS];
Salle salles[MAX_SALLES];
int nb_reservations = 0;
int nb_salles = 0;

// Prototypes
void initialiser_salles();
void afficher_menu();
void creer_reservation();
void afficher_reservations();
void rechercher_reservation();
void modifier_reservation();
void annuler_reservation();
void calculer_statistiques();
void generer_facture(int id);
void sauvegarder_donnees();
void charger_donnees();
int verifier_disponibilite(int salle_id, char* date, char* heure_debut);
int valider_date(char* date);
int valider_heure(char* heure);
int valider_salle_existe(int salle_id);
int valider_nom_client(char* nom);
int comparer_heures(char* heure1, char* heure2);

int main() {
    int choix;

    initialiser_salles();
    charger_donnees();

    printf("\n=== SYSTEME DE GESTION DE RESERVATIONS ===\n");
    printf("Ecole Nationale des Sciences de l'Informatique\n");

    do {
        afficher_menu();
        printf("Votre choix: ");
        scanf("%d", &choix);
        getchar(); // Consommer le retour à la ligne

        switch(choix) {
            case 1:
                creer_reservation();
                break;
            case 2:
                afficher_reservations();
                break;
            case 3:
                rechercher_reservation();
                break;
            case 4:
                modifier_reservation();
                break;
            case 5:
                annuler_reservation();
                break;
            case 6:
                calculer_statistiques();
                break;
            case 7:
                sauvegarder_donnees();
                printf("Donnees sauvegardees avec succes!\n");
                break;
            case 0:
                sauvegarder_donnees();
                printf("Au revoir!\n");
                break;
            default:
                printf("Choix invalide!\n");
        }
    } while(choix != 0);

    return 0;
}

void initialiser_salles() {
    char* noms_salles[] = {"Salle A", "Salle B", "Salle C", "Salle D", "Amphitheatre"};
    int capacites[] = {30, 25, 40, 20, 100};
    for(int i = 0; i < 5; i++) {
        salles[i].id = i + 1;
        strcpy(salles[i].nom, noms_salles[i]);
        salles[i].capacite = capacites[i];
        salles[i].disponible = 1;
    }
    nb_salles = 5;
}

void afficher_menu() {
    printf("\n--- MENU PRINCIPAL ---\n");
    printf("1. Creer une reservation\n");
    printf("2. Afficher toutes les reservations\n");
    printf("3. Rechercher une reservation\n");
    printf("4. Modifier une reservation\n");
    printf("5. Annuler une reservation\n");
    printf("6. Statistiques\n");
    printf("7. Sauvegarder les donnees\n");
    printf("0. Quitter\n");
}

/**
 * Valide le format de la date (JJ/MM/AAAA)
 * Vérifie aussi la validité des jours, mois et années
 */
int valider_date(char* date) {
    int jour, mois, annee;

    // Vérifier le format
    if(strlen(date) != 10 || date[2] != '/' || date[5] != '/') {
        printf("Erreur: Format de date invalide. Utilisez JJ/MM/AAAA\n");
        return 0;
    }

    // Extraire jour, mois, année
    if(sscanf(date, "%2d/%2d/%4d", &jour, &mois, &annee) != 3) {
        printf("Erreur: Date invalide\n");
        return 0;
    }

    // Vérifier les contraintes
    if(annee < 2024 || annee > 2030) {
        printf("Erreur: Annee doit etre entre 2024 et 2030\n");
        return 0;
    }

    if(mois < 1 || mois > 12) {
        printf("Erreur: Mois invalide (doit etre entre 1 et 12)\n");
        return 0;
    }

    // Jours par mois
    int jours_mois[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Année bissextile
    if((annee % 4 == 0 && annee % 100 != 0) || (annee % 400 == 0)) {
        jours_mois[1] = 29;
    }

    if(jour < 1 || jour > jours_mois[mois - 1]) {
        printf("Erreur: Jour invalide pour ce mois\n");
        return 0;
    }

    return 1;
}

/**
 * Valide le format de l'heure (HH:MM)
 * Vérifie que l'heure est entre 00:00 et 23:59
 */
int valider_heure(char* heure) {
    int h, m;

    // Vérifier le format
    if(strlen(heure) != 5 || heure[2] != ':') {
        printf("Erreur: Format d'heure invalide. Utilisez HH:MM\n");
        return 0;
    }

    // Extraire heures et minutes
    if(sscanf(heure, "%2d:%2d", &h, &m) != 2) {
        printf("Erreur: Heure invalide\n");
        return 0;
    }

    // Vérifier les contraintes
    if(h < 0 || h > 23) {
        printf("Erreur: Heure doit etre entre 00 et 23\n");
        return 0;
    }

    if(m < 0 || m > 59) {
        printf("Erreur: Minutes doivent etre entre 00 et 59\n");
        return 0;
    }

    // Contrainte: heures de travail entre 8h et 20h
    if(h < 8 || h >= 20) {
        printf("Erreur: Les reservations sont possibles uniquement entre 08:00 et 20:00\n");
        return 0;
    }

    return 1;
}

/**
 * Compare deux heures au format HH:MM
 * Retourne: -1 si heure1 < heure2, 0 si égales, 1 si heure1 > heure2
 */
int comparer_heures(char* heure1, char* heure2) {
    int h1, m1, h2, m2;
    sscanf(heure1, "%2d:%2d", &h1, &m1);
    sscanf(heure2, "%2d:%2d", &h2, &m2);

    int total1 = h1 * 60 + m1;
    int total2 = h2 * 60 + m2;

    if(total1 < total2) return -1;
    if(total1 > total2) return 1;
    return 0;
}
float calculer_montant(char* heure1, char* heure2, int id) {
    int h1, m1, h2, m2;
    int tarif;

    // Determine the rate based on salle ID
    switch(id) {
        case 1: tarif = 30; break;
        case 2: tarif = 25; break;
        case 3: tarif = 40; break;
        case 4: tarif = 20; break;
        case 5: tarif = 70; break;
        default:
            printf("ID Introuvable\n");
            return 0.0f;
    }

    // Convert times to minutes
    sscanf(heure1, "%2d:%2d", &h1, &m1);
    sscanf(heure2, "%2d:%2d", &h2, &m2);

    int debut_total = h1 * 60 + m1;
    int fin_total = h2 * 60 + m2;
    int duree = fin_total - debut_total;

    if(duree <= 0) return 0.0f;

    // Calculate amount
    float montant = (duree / 60.0f) * tarif;
    return montant;
}


/**
 * Vérifie si une salle existe dans le système
 */
int valider_salle_existe(int salle_id) {
    if(salle_id < 1 || salle_id > nb_salles) {
        printf("Erreur: Salle non existante! ID valides: 1 a %d\n", nb_salles);
        return 0;
    }
    return 1;
}

/**
 * Valide le nom du client
 * Contraintes: non vide, au moins 2 caractères, pas que des espaces
 */
int valider_nom_client(char* nom) {
    int len = strlen(nom);

    // Vérifier la longueur minimale
    if(len < 2) {
        printf("Erreur: Le nom doit contenir au moins 2 caracteres\n");
        return 0;
    }

    // Vérifier que ce n'est pas que des espaces
    int non_espace = 0;
    for(int i = 0; i < len; i++) {
        if(!isspace(nom[i])) {
            non_espace = 1;
            break;
        }
    }

    if(!non_espace) {
        printf("Erreur: Le nom ne peut pas etre vide ou contenir uniquement des espaces\n");
        return 0;
    }

    return 1;
}

void creer_reservation() {
    if(nb_reservations >= MAX_RESERVATIONS) {
        printf("Erreur: Limite de reservations atteinte!\n");
        return;
    }

    Reservation r;

    printf("\n=== NOUVELLE RESERVATION ===\n");

    r.id = nb_reservations + 1;

    // Validation du nom du client
    do {
        printf("Nom du client: ");
        fgets(r.nom_client, MAX_NAME, stdin);
        r.nom_client[strcspn(r.nom_client, "\n")] = 0; //pour enlever /n
    } while(!valider_nom_client(r.nom_client));

    // Affichage et sélection de la salle
    printf("\nSalles disponibles:\n");
    for(int i = 0; i < nb_salles; i++) {
        printf("%d. %s (Capacite: %d)\n", salles[i].id, salles[i].nom, salles[i].capacite);
    }

    // Validation de la salle
    do {
        printf("ID de la salle: ");
        scanf("%d", &r.salle_id);
        getchar();
    } while(!valider_salle_existe(r.salle_id));

    // Validation de la date
    do {
        printf("Date (JJ/MM/AAAA): ");
        fgets(r.date, MAX_DATE, stdin);
        r.date[strcspn(r.date, "\n")] = 0;
    } while(!valider_date(r.date));

    // Validation de l'heure de début
    do {
        printf("Heure debut (HH:MM, entre 08:00 et 20:00): ");
        fgets(r.heure_debut, 10, stdin);
        r.heure_debut[strcspn(r.heure_debut, "\n")] = 0;
    } while(!valider_heure(r.heure_debut));

    // Validation de l'heure de fin
    do {
        printf("Heure fin (HH:MM, entre 08:00 et 20:00): ");
        fgets(r.heure_fin, 10, stdin);
        r.heure_fin[strcspn(r.heure_fin, "\n")] = 0;

        if(!valider_heure(r.heure_fin)) {
            continue;
        }

        // Vérifier que l'heure de fin est après l'heure de début
        if(comparer_heures(r.heure_fin, r.heure_debut) <= 0) {
            printf("Erreur: L'heure de fin doit etre apres l'heure de debut\n");
            continue;
        }

        // Vérifier la durée minimale (au moins 30 minutes)
        int h1, m1, h2, m2;
        sscanf(r.heure_debut, "%2d:%2d", &h1, &m1);
        sscanf(r.heure_fin, "%2d:%2d", &h2, &m2);
        int duree = (h2 * 60 + m2) - (h1 * 60 + m1);

        if(duree < 30) {
            printf("Erreur: La duree minimale de reservation est de 30 minutes\n");
            continue;
        }

        break;
    } while(1);

    // Vérifier la disponibilité
    if(verifier_disponibilite(r.salle_id, r.date, r.heure_debut)) {
        r.statut = 1;
        reservations[nb_reservations] = r;
        nb_reservations++;
        printf("\n*** Reservation creee avec succes! ID: %d ***\n", r.id);
        generer_facture(r.id);
    } else {
        printf("\nErreur: Salle non disponible pour cette date/heure!\n");
        printf("Verifiez les reservations existantes.\n");
    }
}

void afficher_reservations() {
    printf("\n=== LISTE DES RESERVATIONS ===\n");

    if(nb_reservations == 0) {
        printf("Aucune reservation.\n");
        return;
    }

    int compteur = 0;
    for(int i = 0; i < nb_reservations; i++) {
        Reservation* r = &reservations[i];
        if(r->statut == 1) {
            compteur++;
            printf("\nID: %d\n", r->id);
            printf("Client: %s\n", r->nom_client);
            printf("Salle: %s\n", salles[r->salle_id - 1].nom);
            printf("Date: %s\n", r->date);
            printf("Horaire: %s - %s\n", r->heure_debut, r->heure_fin);
            printf("Statut: Confirmee\n");
            printf("------------------------\n");
        }
    }

    if(compteur == 0) {
        printf("Aucune reservation confirmee.\n");
    }
}

void rechercher_reservation() {
    int id;
    printf("\nID de la reservation: ");
    scanf("%d", &id);

    for(int i = 0; i < nb_reservations; i++) {
        if(reservations[i].id == id) {
            Reservation* r = &reservations[i];
            printf("\n=== RESERVATION TROUVEE ===\n");
            printf("ID: %d\n", r->id);
            printf("Client: %s\n", r->nom_client);

            // Vérifier que la salle existe avant de l'afficher
            if(valider_salle_existe(r->salle_id)) {
                printf("Salle: %s\n", salles[r->salle_id - 1].nom);
            } else {
                printf("Salle: Erreur - Salle non existante (ID: %d)\n", r->salle_id);
            }

            printf("Date: %s\n", r->date);
            printf("Horaire: %s - %s\n", r->heure_debut, r->heure_fin);
            printf("Statut: %s\n", r->statut ? "Confirmee" : "Annulee");
            return;
        }
    }
    printf("Erreur: Reservation non trouvee (ID inexistant)\n");
}

void modifier_reservation() {
    int id;
    printf("\nID de la reservation a modifier: ");
    scanf("%d", &id);
    getchar();

    for(int i = 0; i < nb_reservations; i++) {
        if(reservations[i].id == id) {
            Reservation* r = &reservations[i];

            // Vérifier si la réservation est annulée
            if(r->statut == 0) {
                printf("Erreur: Impossible de modifier une reservation annulee\n");
                return;
            }

            printf("\n=== MODIFIER RESERVATION ===\n");

            // Validation de la nouvelle date
            char nouvelle_date[MAX_DATE];
            do {
                printf("Nouvelle date (actuelle: %s) [JJ/MM/AAAA]: ", r->date);
                fgets(nouvelle_date, MAX_DATE, stdin);
                nouvelle_date[strcspn(nouvelle_date, "\n")] = 0;
            } while(!valider_date(nouvelle_date));

            // Validation de la nouvelle heure de début
            char nouvelle_heure_debut[10];
            do {
                printf("Nouvelle heure debut (actuelle: %s) [HH:MM]: ", r->heure_debut);
                fgets(nouvelle_heure_debut, 10, stdin);
                nouvelle_heure_debut[strcspn(nouvelle_heure_debut, "\n")] = 0;
            } while(!valider_heure(nouvelle_heure_debut));

            // Validation de la nouvelle heure de fin
            char nouvelle_heure_fin[10];
            do {
                printf("Nouvelle heure fin (actuelle: %s) [HH:MM]: ", r->heure_fin);
                fgets(nouvelle_heure_fin, 10, stdin);
                nouvelle_heure_fin[strcspn(nouvelle_heure_fin, "\n")] = 0;

                if(!valider_heure(nouvelle_heure_fin)) {
                    continue;
                }

                if(comparer_heures(nouvelle_heure_fin, nouvelle_heure_debut) <= 0) {
                    printf("Erreur: L'heure de fin doit etre apres l'heure de debut\n");
                    continue;
                }

                break;
            } while(1);

            // Appliquer les modifications
            strcpy(r->date, nouvelle_date);
            strcpy(r->heure_debut, nouvelle_heure_debut);
            strcpy(r->heure_fin, nouvelle_heure_fin);

            printf("\n*** Reservation modifiee avec succes! ***\n");
            return;
        }
    }
    printf("Erreur: Reservation non trouvee (ID inexistant)\n");
}

void annuler_reservation() {
    int id;
    printf("\nID de la reservation a annuler: ");
    scanf("%d", &id);

    for(int i = 0; i < nb_reservations; i++) {
        if(reservations[i].id == id) {
            if(reservations[i].statut == 0) {
                printf("Erreur: Cette reservation est deja annulee\n");
                return;
            }
            reservations[i].statut = 0;
            printf("* Reservation annulee avec succes! ***\n");
            return;
        }
    }
    printf("Erreur: Reservation non trouvee (ID inexistant)\n");
}

void calculer_statistiques() {
    int confirmees = 0, annulees = 0;
    int salles_populaires[MAX_SALLES] = {0};

    for(int i = 0; i < nb_reservations; i++) {
        if(reservations[i].statut == 1) {
            confirmees++;
            // Vérifier que la salle existe avant de compter
            if(valider_salle_existe(reservations[i].salle_id)) {
                salles_populaires[reservations[i].salle_id - 1]++;
            }
        } else {
            annulees++;
        }
    }

    printf("\n=== STATISTIQUES ===\n");
    printf("Total reservations: %d\n", nb_reservations);
    printf("Confirmees: %d\n", confirmees);
    printf("Annulees: %d\n", annulees);
    printf("Taux de confirmation: %.2f%%\n",
           nb_reservations > 0 ? (confirmees * 100.0 / nb_reservations) : 0);

    printf("\nSalles les plus populaires:\n");
    int aucune_reservation = 1;
    for(int i = 0; i < nb_salles; i++) {
        if(salles_populaires[i] > 0) {
            printf("%s: %d reservation(s)\n", salles[i].nom, salles_populaires[i]);
            aucune_reservation = 0;
        }
    }

    if(aucune_reservation) {
        printf("Aucune reservation confirmee pour le moment.\n");
    }
}

void generer_facture(int id) {
    for(int i = 0; i < nb_reservations; i++) {
        if(reservations[i].id == id) {
            Reservation* r = &reservations[i];
            FILE* f = fopen("factures.txt", "a");
            if (!f) {
                printf("Erreur: Impossible d'ouvrir le fichier de factures\n");
                return;
            }
            printf("\n======== FACTURE ========\n");
            printf("ENSI - Systeme de Reservation\n");
            printf("=========================\n");
            printf("Reservation ID: %d\n", r->id);
            printf("Client: %s\n", r->nom_client);

            // Vérifier que la salle existe
            if(valider_salle_existe(r->salle_id)) {
                printf("Salle: %s\n", salles[r->salle_id - 1].nom);
            } else {
                printf("Salle: Erreur - Salle non existante\n");
            }

            printf("Date: %s\n", r->date);
            printf("Horaire: %s - %s\n", r->heure_debut, r->heure_fin);
            printf("Montant: %.2f TND\n" ,calculer_montant(r->heure_debut, r->heure_fin,r->salle_id));
            printf("=========================\n");
            fprintf(f, "\n======== FACTURE ========\n");
            fprintf(f, "ENSI - Systeme de Reservation\n");
            fprintf(f, "=========================\n");
            fprintf(f, "Reservation ID: %d\n", r->id);
            fprintf(f, "Client: %s\n", r->nom_client);
            if(valider_salle_existe(r->salle_id)) {
                fprintf(f, "Salle: %s\n", salles[r->salle_id - 1].nom);
            } else {
                fprintf(f, "Salle: Erreur - Salle non existante\n");
            }
            fprintf(f, "Date: %s\n", r->date);
            fprintf(f, "Horaire: %s - %s\n", r->heure_debut, r->heure_fin);
            fprintf(f, "Montant: %.2f TND\n" ,calculer_montant(r->heure_debut, r->heure_fin, r->salle_id));
            fprintf(f, "=========================\n");

            fclose(f);
            return;
        }
    }
}

/**
 * Vérifie si une salle est disponible à une date et heure données
 * Retourne 1 si disponible, 0 sinon
 */
int verifier_disponibilite(int salle_id, char* date, char* heure_debut) {
    // Vérifier d'abord que la salle existe
    if(!valider_salle_existe(salle_id)) {
        return 0;
    }

    for(int i = 0; i < nb_reservations; i++) {
        if(reservations[i].salle_id == salle_id &&
           strcmp(reservations[i].date, date) == 0 &&
           reservations[i].statut == 1) {
            // Vérifier le chevauchement des horaires
            if(strcmp(reservations[i].heure_debut, heure_debut) == 0) {
                return 0;
            }
        }
    }
    return 1;
}

void sauvegarder_donnees() {
    FILE* f = fopen("reservations.txt", "w");
    if (!f) {
        printf("Erreur: Impossible de sauvegarder les donnees\n");
        return;
    }

    // Écrire chaque réservation sur une ligne
    for (int i = 0; i < nb_reservations; i++) {
        Reservation r = reservations[i];
        fprintf(f, "Reservation ID: %d\nNom: %s\nSalle ID: %d\nDate: %s\nHeure de debut: %s\nHeure de fin: %s\nStatut: %d\n\n",
                r.id,
                r.nom_client,
                r.salle_id,
                r.date,
                r.heure_debut,
                r.heure_fin,
                r.statut);
    }

    fclose(f);
    printf("Donnees sauvegardees avec succes!\n");
}
void charger_donnees() {
    FILE* f = fopen("reservations.txt", "r");
    if (!f) {
        printf("Aucune sauvegarde trouvee. Creation d'une nouvelle base.\n");
        nb_reservations = 0;
        return;
    }

    nb_reservations = 0;

    while (!feof(f) && nb_reservations < MAX_RESERVATIONS) {
        Reservation r;

        if (fscanf(f, "Reservation ID: %d\n", &r.id) != 1) break;

        fscanf(f, "Nom: %49[^\n]\n", r.nom_client);
        fscanf(f, "Salle ID: %d\n", &r.salle_id);
        fscanf(f, "Date: %10[^\n]\n", r.date);
        fscanf(f, "Heure de debut: %5[^\n]\n", r.heure_debut);
        fscanf(f, "Heure de fin: %5[^\n]\n", r.heure_fin);
        fscanf(f, "Statut: %d\n", &r.statut);

        reservations[nb_reservations++] = r;
    }

    fclose(f);
    printf("Donnees chargees avec succes!\n");
}
