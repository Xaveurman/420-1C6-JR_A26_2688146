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

void afficherMenu(string& message);
using namespace std;

vector<emprunt> lireFichierEtudiants(const string& nomFichier);

int main()
{
	string message = "";
	setlocale(LC_ALL, "fr_CA.UTF-8");
	afficherMenu(message);

	vector<emprunt> etudiants = lireFichierEtudiants(FICHIER_EMPRUNT_LECTURE);

	for (size_t i = 0; i < etudiants.size(); i++)
	{
		cout << format("etudiants[{}] - Prenom: {}, Nom : {}, Age : {}\n",
			i,
			etudiants[i].identifiantLivre,
			etudiants[i].identifiantMembre,
			etudiants[i].dateDebutEmprunt );
	}

	return 0;

}


vector<emprunt> lireFichierEtudiants(const string& nomFichier)
{
	// Créer un vecteur pour ajouter données
	vector<emprunt> etudiants;

	// lire le fichier
	ifstream fichierEtudiants;
	fichierEtudiants.open(nomFichier, ios::in);

	// verifier que le fichier existe
	if (!fichierEtudiants.is_open())
	{
		cout << format("Erreur : impossible d'ouvrir le fichier {} en lecture.\n", nomFichier);
		return etudiants;
	}

	int compteurLigne = 0;
	string ligne;
	while (getline(fichierEtudiants, ligne))
	{
		++compteurLigne;
		
		vector<string> tokens = split(ligne, '|');

		if (tokens.size() != 3)
		{
			cout << format("Erreur : Ligne {} - Nombre delimiteurs invalide: {} - {}\n", compteurLigne, tokens.size(), ligne);
			continue;
		}

		emprunt etudiant;

		if (!tryParseInt(tokens[0], etudiant.identifiantLivre))
		{
			cout << format("Erreur : Ligne {} - Identifiant livre '{}' invalide.\n", compteurLigne, tokens[0]);
			continue;
		}

			if (!tryParseInt(tokens[1], etudiant.identifiantMembre))
			{
				cout << format("Erreur : Ligne {} - Identifiant membre '{}' invalide.\n", compteurLigne, tokens[1]);
				continue;
			}
		if (!tryParseInt(tokens[2], etudiant.dateDebutEmprunt))
		{
			cout << format("Erreur : Ligne {} - Date debut emprunt '{}' invalide.\n", compteurLigne, tokens[2]);
			continue;
		}

		etudiants.push_back(etudiant);
	}

	return etudiants;
}
