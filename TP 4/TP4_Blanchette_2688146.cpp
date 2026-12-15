//	Auteur : Xavier Blanchete
//	Date : 2026-11-16
//	Description : TP 4 BIBLIOTHÈQUE


#include <ctime>
#include <format>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Chaine.h"
#include "Constantes.h"
#include "Emprunt.h"
#include "Fichier.h"
#include "Livre.h"
#include "Membre.h"
#include "Reservation.h"
#include "Structs.h"

using namespace std;

vector<emprunt> lireFichierEmprunt(const string& nomFichier);
vector<livre> lireFichierLivre(const string& nomFichier);
vector<membre> lireFichierMembre(const string& nomFichier);
vector<reservation> lireFichierReservation(const string& nomFichier);

bool tryParseInt(const string& chaine, int& entier);
bool tryParseDouble(const string& chaine, double& nombreVirgule);

void afficherLivreListe(const vector<livre>& infoLivre);
void rechercheLivre(const vector<livre>& infoLivre);
void modifierCopie(vector<livre>& infoLivre);
void supprimerLivre(vector<livre>& infoLivre);
int main()
{
    setlocale(LC_ALL, "en_US.UTF-8");

    // Chargement des fichiers au lancement
    vector<emprunt> empruntLivre = lireFichierEmprunt(FICHIER_EMPRUNT_LECTURE);
    vector<livre>     infoLivre = lireFichierLivre(FICHIER_LIVRE_LECTURE);
    vector<membre>    listeMembre = lireFichierMembre(FICHIER_MEMBRE_LECTURE);
    vector<reservation> reservationLivre = lireFichierReservation(FICHIER_RESERVATION_LECTURE);

    bool programmeEnCours = true;

    // boucle du menu principale
    while (programmeEnCours)
    {
        cout << "**************************************************************\n";
        cout << "*              Systeme de gestion de bibliotheque            *\n";
        cout << "*              Par Xavier Blanchette (2688146)               *\n";
        cout << "**************************************************************\n\n";
        cout << "Date : 2026 / 11 / 26 (Jour 330) # Programme debute toujours au jour 330\n\n";

        // Afficher des messages d'erreurs lors de la lecture des fichier

        cout << "Contenu de la Bibliotheque :\n";
        cout << format("- {} livres\n", infoLivre.size());
        cout << format("- {} membres\n", listeMembre.size());
        cout << format("- {} emprunts actifs\n", empruntLivre.size());
        cout << format("- {} reservations actives\n\n", reservationLivre.size());

        cout << "-- - Menu principal-- -\n\n";
        cout << "1) Gestion des livres\n";
        cout << "2) Gestion des membres\n";
        cout << "3) Emprunts et reservations\n";
        cout << "4) Afficher rapport\n\n";
        cout << "0) Sauvegarder et quitter\n\n";
        cout << "Entrer votre choix : ";

        int choix;
        cin >> choix;

        switch (choix)
        {
           // GESTION DES LIVRES
        case 1:
        {
            bool retourMenuPrincipal = false;

            while (!retourMenuPrincipal)
            {
                cout << "\n--- Gestion des livres---\n\n";
                cout << "1) Afficher tous les livres\n";
                cout << "2) Rechercher un livre\n";
                cout << "3) Modifier le nombre de copies d'un livre\n";
                cout << "4) Ajouter un livre\n";
                cout << "5) Supprimer un livre\n\n";
                cout << "0) Retourner au menu principal\n\n";
                cout << "Entrer votre choix : ";

                int choix1;
                cin >> choix1;

                switch (choix1)
                {
                // Afficher tous les livres
                case 1: 
                {
                    afficherLivreListe(infoLivre);
                    break;
                }
                // Rechercher un livre
                case 2: 
                {
                    rechercheLivre(infoLivre);
                    break;
                }

                case 3: // Modifier nombre de copies
                {
                    modifierCopie(infoLivre);
                    break;
                }

                case 4: // Ajouter un livre
                {
                    
                }

                case 5: // Supprimer un livre
                {
                    supprimerLivre(infoLivre);
                    break;
                }

                case 0: // Retour au menu principal
                    retourMenuPrincipal = true;
                    break;

                default:
                    cout << "Erreur : le choix est invalide.\n";
                    break;
                }
            }
            break; // fin du case 1 du menu principal
        }

        // GESTION DES MEMBRES
        case 2:
        {
            bool retourMenuPrincipal = false;

            while (!retourMenuPrincipal)
            {
                cout << "\n--- Gestion des membres---\n\n";
                cout << "1) Afficher tous les membres\n";
                cout << "2) Ajouter un membre\n";
                cout << "3) Supprimer un membre\n\n";
                cout << "0) Retourner au menu principal\n\n";
                cout << "Entrer votre choix : ";

                int choix2;
                cin >> choix2;

                switch (choix2)
                {
                case 1:
                {
                    cout << "ID  Nom                          Telephone               Categorie  Amendes\n";
                    cout << "----------------------------------------------------------------------------\n";
                    for (size_t i = 0; i < listeMembre.size(); i++)
                    {
                        cout << format("{:<3}  {:<26}  {:<21}  {:<10}  {:<7}\n",
                            listeMembre[i].identifiantMembre,
                            listeMembre[i].nomMembre,
                            listeMembre[i].numeroTelephone,
                            listeMembre[i].typeMembre,
                            listeMembre[i].amende);
                    }
                    break;
                }
                case 2:
                    //ajoute de membre
                    break;
                case 3:
                { // supprimer un membre
                    cout << "Identifiant du membre : ";
                    // trouver l'id du membre
                    int idRecherche;
                    // Vérifier que l'utilisateur a bien tapé un nombre
                    if (!(cin >> idRecherche))
                    {

                        cin.clear();
                        cin.ignore();
                        // on vide le cin pour évité les buges
                        cout << "Erreur : le valeur entree n'est pas un nombre entier.\n";
                        break;
                    }
                    // rechercher si le membre existe
                    int index = -1;
                    for (size_t i = 0; i < listeMembre.size(); i++)
                    {
                        if (listeMembre[i].identifiantMembre == idRecherche)
                        {
                            // changer index pour continuer dans le prog et dire en gros que on à trouver un membre
                            index = i;
                            break;
                        }
                    }
                    // le membre n'existe pas erreur
                    if (index == -1)
                    {
                        cout << format("Erreur : le memrbe '{}' n'existe pas.\n", idRecherche);
                        break;
                    }

                    cout << format("Supprimer le membre '{}' ? (O/N) : ", listeMembre[index].identifiantMembre);
                    char confirmation;
                    cin >> confirmation;

                    bool supprimer = false;
                    if (confirmation == 'o' || confirmation == 'O')
                        supprimer = true;
                    else if (confirmation == 'n' || confirmation == 'N')
                        supprimer = false;
                    else
                    {
                        cout << format("Erreur : choix '{}' invalide, la valeur doit etre 'O' ou 'N'.\n", confirmation);
                        break;
                    }

                    if (supprimer)
                    {
                        listeMembre.erase(listeMembre.begin() + index);
                        cout << format("membre '{}' supprime avec succes.\n", idRecherche);
                    }
                    else
                    {
                        cout << "Suppression annulee.\n";
                    }
                }
                    break;
                case 0:
                    retourMenuPrincipal = true;
                    break;
                default:
                    cout << "Erreur : le choix est invalide.\n";
                    break;
                }
            }
            break;
        }


        //  EMPRUNTS ET RESERVATIONS

        case 3:
            cout << "--- Emprunts et reservations (a implementer) ---\n";
            break;


            // AFFICHER RAPPORT

        case 4:
            cout << "--- Rapport (a implementer) ---\n";
            break;

        case 0:
            programmeEnCours = false;
            break;

        default:
            cout << "Erreur : le choix est invalide.\n";
            break;
        }
    }

    return 0;
}
