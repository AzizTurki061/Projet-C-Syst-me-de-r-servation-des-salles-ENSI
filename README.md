# Projet-C-Syst-me-de-r-servation-des-salles-ENSI
Système de Réservation de Salles
Description

Ceci est un programme en C pour la gestion des réservations de salles à l’ENSI (École Nationale des Sciences de l'Informatique).
Il permet aux utilisateurs de créer, modifier, annuler et consulter des réservations. Le système génère également des factures et fournit des statistiques sur l’utilisation des salles.

Fonctionnalités principales :

Créer, consulter, rechercher, modifier et annuler des réservations.

Valider les informations saisies : dates, horaires, ID de salle et noms des clients.

Vérifier la disponibilité des salles avant de confirmer une réservation.

Calculer le coût des réservations selon le type de salle et la durée.

Générer des factures pour chaque réservation.

Sauvegarder et charger les réservations à partir d’un fichier texte (reservations.txt).

Afficher des statistiques : nombre de réservations confirmées/annulées, salles les plus populaires.

Menu principal

Après le lancement du programme, vous verrez le menu suivant :

--- MENU PRINCIPAL ---
1. Créer une réservation
2. Afficher toutes les réservations
3. Rechercher une réservation
4. Modifier une réservation
5. Annuler une réservation
6. Statistiques
7. Sauvegarder les données
0. Quitter

Explications des options :

Créer une réservation : Ajouter une nouvelle réservation en indiquant le nom du client, la salle, la date, l’heure de début et l’heure de fin.

Afficher toutes les réservations : Afficher toutes les réservations confirmées.

Rechercher une réservation : Rechercher une réservation à partir de son ID.

Modifier une réservation : Modifier la date ou l’heure d’une réservation existante.

Annuler une réservation : Annuler une réservation en utilisant son ID.

Statistiques : Afficher des statistiques sur les réservations.

Sauvegarder les données : Sauvegarder les réservations actuelles dans reservations.txt.

Quitter : Quitter le programme et sauvegarder automatiquement les données.

Fonctionnement

Les salles sont pré-définies dans le système avec des capacités et des tarifs différents.

Les réservations sont validées pour la date, l’heure et la disponibilité de la salle.

Des factures sont générées indiquant les informations du client, la salle, la date, l’horaire et le coût.

Les données sont persistées dans un fichier texte, ce qui permet de les conserver entre les différentes exécutions du programme.



