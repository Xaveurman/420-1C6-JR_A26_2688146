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

void afficherLivreListe(const vector<livre>& infoLivre)
{ 
cout << "ID  Titre                          Auteur                        Genre         Annee  Copies\n";
cout << "------------------------------------------------------------------------------------------\n";
for (size_t i = 0; i < infoLivre.size(); i++)
{
    cout << format("{:<3}  {:<26}  {:<26}  {:<13}  {:<5}  {:<6}\n",
        infoLivre[i].identifiantLivre,
        infoLivre[i].nomLivre,
        infoLivre[i].auteur,
        infoLivre[i].typeLivre,
        infoLivre[i].datePublication,
        infoLivre[i].nombreCopie);
}
cout << format("{} livres au total\n", infoLivre.size());

}
void rechercheLivre(const vector<livre>& infoLivre)
{
    // Vider le cin car sinon il lit genre \n
    cin.ignore();		
    cout << "\nEntrer le nom du livre a rechercher : ";
    // Enregistrer la ligne de texte dans variable recherche
    string recherche;
    getline(cin, recherche);
    // Crée une boucle pour qu'il trouve plusieur livres
    bool trouve = false;
    cout << "ID  Titre                          Auteur                        Genre         Annee  Copies\n";
    cout << "------------------------------------------------------------------------------------------\n";
    for (size_t i = 0; i < infoLivre.size(); i++)
    {
        string titreLower = infoLivre[i].nomLivre;
        string rechercheLower = recherche;
        toLower(titreLower);
        toLower(rechercheLower);
        // .find() recherche le nom parmi .nomLivre dans livres.txt
        // string::npos regarde si une position est bonne et valide la recherche
        if (titreLower.find(rechercheLower) != string::npos)
        {
            cout << format("{:<3}  {:<26}  {:<26}  {:<13}  {:<5}  {:<6}\n",
                infoLivre[i].identifiantLivre,
                infoLivre[i].nomLivre,
                infoLivre[i].auteur,
                infoLivre[i].typeLivre,
                infoLivre[i].datePublication,
                infoLivre[i].nombreCopie);
            trouve = true;
            // boucle continue pour trouver les autre correct
        }
    }
    if (!trouve)
        cout << "\nPas de livres trouves\n";
   
}

void modifierCopie(vector<livre>& infoLivre)
{
    cout << "Entrer l'ID du livre a modifier : ";
    int idRecherche;
    if (!(cin >> idRecherche))
    {
        cin.clear();
        cin.ignore();
        cout << "Erreur : le valeur entree n'est pas un nombre entier.\n";
        return;
    }

    bool trouve = false;
    for (size_t i = 0; i < infoLivre.size(); i++)
    {
        if (infoLivre[i].identifiantLivre == idRecherche)
        {
            cout << "Entrer le nouveau nombre de copies : ";
            int nouveauNombre = 0;
            if (!(cin >> nouveauNombre))
            {
                cin.clear();
                cin.ignore();
                cout << "Erreur : le valeur entree n'est pas un nombre entier.\n";
                break;
            }
            int ancienNombreCopie = infoLivre[i].nombreCopie;
            infoLivre[i].nombreCopie = nouveauNombre;
            cout << format("Livre {} passe de {} a {} copies.\n", idRecherche, ancienNombreCopie, nouveauNombre);
            trouve = true;
            break;
        }
    }
    if (!trouve)
        cout << format("Erreur : le livre {} n'existe pas.\n", idRecherche);
}
void supprimerLivre(vector<livre>& infoLivre)
{ 
    cout << "Identifiant du livre : ";
    // trouver l'id du livre
    int idRecherche;
    // Vérifier que l'utilisateur a bien tapé un nombre
    if (!(cin >> idRecherche))
    {  

        cin.clear();
        cin.ignore();
        // on vide le cin pour évité les buges
        cout << "Erreur : le valeur entree n'est pas un nombre entier.\n";
        return;
    }
    // rechercher si le livre existe
    int index = -1;
    for (size_t i = 0; i < infoLivre.size(); i++)
    {
        if (infoLivre[i].identifiantLivre == idRecherche)
        {
            // changer index pour continuer dans le prog et dire en gros que on à trouver un livre
            index = i; 
            break;
        }
    }
    // le livre n'existe pas erreur
    if (index == -1)
    {
        cout << format("Erreur : le livre '{}' n'existe pas.\n", idRecherche);
        return;
    }
    
    cout << format("Supprimer le livre '{}' ? (O/N) : ", infoLivre[index].nomLivre);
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
        return;
    }
    
    if (supprimer)
    {
        infoLivre.erase(infoLivre.begin() + index);
        cout << format("Livre '{}' supprime avec succes.\n", idRecherche);
    }
    else
    {
        cout << "Suppression annulee.\n";
    }
}