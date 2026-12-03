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

vector<emprunt> lireFichierEmprunt(const string& nomFichier);
vector<livre> lireFichierLivre(const string& nomFichier);
vector<membre> lireFichierMembre(const string& nomFichier);

int main()
{
	string message = "";
	setlocale(LC_ALL, "fr_CA.UTF-8");
	afficherMenu(message);


	// EMPRUNT LIVRE
	vector<emprunt> empruntLivre = lireFichierEmprunt(FICHIER_EMPRUNT_LECTURE);

	for (size_t i = 0; i < empruntLivre.size(); i++)
	{
		cout << format("[{}] - Id livre : {}, Id Membre : {}, Jour de l'emprunt : {}\n",
			i,
			empruntLivre[i].identifiantLivre,
			empruntLivre[i].identifiantMembre,
			empruntLivre[i].dateDebutEmprunt );
	}



	// LIVRES DISPONIBLE
	vector<livre> infoLivre = lireFichierLivre(FICHIER_LIVRE_LECTURE);

	for (size_t i = 0; i < infoLivre.size(); i++)
	{
		cout << format("[{}] - Id livre : {}, nom du Livre : {}, auteur : {}, genre du livre : {}, date publication : {}, Nombre copie : {}\n",
			i,
			infoLivre[i].identifiantLivre,
			infoLivre[i].nomLivre,
			infoLivre[i].auteur,
			infoLivre[i].typeLivre,
			infoLivre[i].datePublication,
			infoLivre[i].nombreCopie);
	}

	

	vector<membre> listeMembre = lireFichierMembre(FICHIER_MEMBRE_LECTURE);

	for (size_t i = 0; i < listeMembre.size(); i++)
	{
		cout << format("[{}] - Id membre : {}, nom membre : {}, numero de telephone : {}, type membre : {}, amende : {:.3f}\n",
			i,
			listeMembre[i].identifiantMembre,
			listeMembre[i].nomMembre,
			listeMembre[i].numeroTelephone,
			listeMembre[i].typeMembre,
			listeMembre[i].amende);
	}

	return 0;

}

vector<emprunt> lireFichierEmprunt(const string& nomFichier)
{
	// Créer un vecteur pour ajouter données
	vector<emprunt> Emprunts;

	// lire le fichier
	ifstream fichierEmprunt;
	fichierEmprunt.open(nomFichier, ios::in);

	// verifier que le fichier existe
	if (!fichierEmprunt.is_open())
	{
		cout << format("Erreur : impossible d'ouvrir le fichier {} en lecture.\n", nomFichier);
		return Emprunts;
	}

	int compteurLigne = 0;
	string ligne;
	while (getline(fichierEmprunt, ligne))
	{
		++compteurLigne;

		vector<string> tokens = split(ligne, '|');

		if (tokens.size() != 3)
		{
			cout << format("Erreur : Ligne {} - Nombre delimiteurs invalide: {} - {}\n", compteurLigne, tokens.size(), ligne);
			continue;
		}

		emprunt empruntLivre;

		if (!tryParseInt(tokens[0], empruntLivre.identifiantLivre))
		{
			cout << format("Erreur : Ligne {} - Identifiant livre '{}' invalide.\n", compteurLigne, tokens[0]);
			continue;
		}

		if (!tryParseInt(tokens[1], empruntLivre.identifiantMembre))
		{
			cout << format("Erreur : Ligne {} - Identifiant membre '{}' invalide.\n", compteurLigne, tokens[1]);
			continue;
		}
		if (!tryParseInt(tokens[2], empruntLivre.dateDebutEmprunt))
		{
			cout << format("Erreur : Ligne {} - Date debut emprunt '{}' invalide.\n", compteurLigne, tokens[2]);
			continue;
		}

		Emprunts.push_back(empruntLivre);
	}

	return Emprunts;
}


vector<livre> lireFichierLivre(const string& nomFichier)
{
	// Créer un vecteur pour ajouter données
	vector<livre> livres;

	// lire le fichier
	ifstream fichierLivre;
	fichierLivre.open(nomFichier, ios::in);

	// verifier que le fichier existe
	if (!fichierLivre.is_open())
	{
		cout << format("Erreur : impossible d'ouvrir le fichier {} en lecture.\n", nomFichier);
		return livres;
	}

	int compteurLigne = 0;
	string ligne;
	while (getline(fichierLivre, ligne))
	{
		++compteurLigne;
		
		vector<string> tokens = split(ligne, ';');

		if (tokens.size() != 6)
		{
			cout << format("Erreur : Ligne {} - Nombre delimiteurs invalide: {} - {}\n", compteurLigne, tokens.size(), ligne);
			continue;
		}

		livre infoLivre;

		if (!tryParseInt(tokens[0], infoLivre.identifiantLivre))
		{
			cout << format("Erreur : Ligne {} - Identifiant livre '{}' invalide.\n", compteurLigne, tokens[0]);
			continue;
		}

			infoLivre.nomLivre = tokens[1];
			if (infoLivre.nomLivre.empty())
			{
				cout << format("Erreur : Ligne {} - Nom vide.\n", compteurLigne);
				continue;
			}
			infoLivre.auteur = tokens[2];
			if (infoLivre.auteur.empty())
			{
				cout << format("Erreur : Ligne {} - Auteur vide.\n", compteurLigne);
				continue;
			}
			if (!tryParseInt(tokens[3], infoLivre.typeLivre))
			{
				cout << format("Erreur : Ligne {} - type de livre '{}' invalide.\n", compteurLigne, tokens[3]);
				continue;
			}
			if (!tryParseInt(tokens[4], infoLivre.datePublication))
			{
				cout << format("Erreur : Ligne {} - date publication '{}' invalide.\n", compteurLigne, tokens[4]);
				continue;
			}
			if (!tryParseInt(tokens[5], infoLivre.nombreCopie))
			{
				cout << format("Erreur : Ligne {} - nombre copie '{}' invalide.\n", compteurLigne, tokens[5]);
				continue;
			}

		livres.push_back(infoLivre);
	}

	return livres;
}

vector<membre> lireFichierMembre(const string& nomFichier)
{
	// Créer un vecteur pour ajouter données
	vector<membre> membreinfo;

	// lire le fichier
	ifstream fichierMembre;
	fichierMembre.open(nomFichier, ios::in);

	// verifier que le fichier existe
	if (!fichierMembre.is_open())
	{
		cout << format("Erreur : impossible d'ouvrir le fichier {} en lecture.\n", nomFichier);
		return membreinfo;
	}

	int compteurLigne = 0;
	string ligne;
	while (getline(fichierMembre, ligne))
	{
		++compteurLigne;

		vector<string> tokens = split(ligne, ',');

		if (tokens.size() != 5)
		{
			cout << format("Erreur : Ligne {} - Nombre delimiteurs invalide: {} - {}\n", compteurLigne, tokens.size(), ligne);
			continue;
		}

		membre listeMembre;

		if (!tryParseInt(tokens[0], listeMembre.identifiantMembre))
		{
			cout << format("Erreur : Ligne {} - Identifiant membre '{}' invalide.\n", compteurLigne, tokens[0]);
			continue;
		}

		listeMembre.nomMembre = tokens[1];
		if (listeMembre.nomMembre.empty())
		{
			cout << format("Erreur : Ligne {} - Nom membre vide.\n", compteurLigne);
			continue;
		}
		listeMembre.numeroTelephone = tokens[2];
		if (listeMembre.numeroTelephone.empty())
		{
			cout << format("Erreur : Ligne {} - numero de telephone vide.\n", compteurLigne);
			continue;
		}
		if (!tryParseInt(tokens[3], listeMembre.typeMembre))
		{
			cout << format("Erreur : Ligne {} - type de membre '{}' invalide.\n", compteurLigne, tokens[3]);
			continue;
		}
		if (!tryParseDouble(tokens[4], listeMembre.amende))
		{
			cout << format("Erreur : Ligne {} - amende '{}' invalide.\n", compteurLigne, tokens[4]);
			continue;
		}

		membreinfo.push_back(listeMembre);
	}

	return membreinfo;
}