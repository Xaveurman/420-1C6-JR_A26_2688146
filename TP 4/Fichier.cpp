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
// lire le fichier emprunts.txt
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
		// séparer chaque une des variables
		vector<string> tokens = split(ligne, '|');
		// verifier si il y a bien 3 varriable dans une ligne
		if (tokens.size() != 3)
		{
			cout << format("Erreur : Ligne {} - Nombre delimiteurs invalide: {} - {}\n", compteurLigne, tokens.size(), ligne);
			continue;
		}

		emprunt empruntLivre;
		// verifer si les lignes de données sont bonnes
		if (!tryParseInt(tokens[0], empruntLivre.identifiantLivre))
		{
			cout << format("Erreur : Ligne {} - Identifiant livre '{}' invalide.\n", compteurLigne, tokens[0]);
			continue;
		}
		//TODO refuser les membre avec nombre negatif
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

// lire fichier livres.txt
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
		// séparer chaque une des variables
		vector<string> tokens = split(ligne, ';');
		// verifier si il y a bien 6 varriable dans une ligne
		if (tokens.size() != 6)
		{
			cout << format("Erreur : Ligne {} - Nombre delimiteurs invalide: {} - {}\n", compteurLigne, tokens.size(), ligne);
			continue;
		}

		livre infoLivre;
		// verifer si les lignes de données sont bonnes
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
		if (infoLivre.typeLivre < 0 || infoLivre.typeLivre > 99)
		{
			cout << format("Erreur : Ligne {} invalide.\n", compteurLigne);
			continue;
		}

		livres.push_back(infoLivre);
	}

	return livres;
}

// lire fichier membres.csv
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
		// séparer chaque une des variables
		vector<string> tokens = split(ligne, ',');
		// verifier si il y a bien 5 varriable dans une ligne
		if (tokens.size() != 5)
		{
			cout << format("Erreur : Ligne {} - Nombre delimiteurs invalide: {} - {}\n", compteurLigne, tokens.size(), ligne);
			continue;
		}

		membre listeMembre;
		// verifer si les lignes de données sont bonnes
		//todo refuser les membres avec nombres negatif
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
			cout << format("Erreur : Ligne {} - amende invalide.\n", compteurLigne);
			continue;
		}
		if (listeMembre.typeMembre < 0 || listeMembre.typeMembre > 4)
		{
			cout << format("Erreur : Ligne {} invalide.\n", compteurLigne);
			continue;
		}


		membreinfo.push_back(listeMembre);
	}

	return membreinfo;
}

// lire fichier reservations.txt
vector<reservation> lireFichierReservation(const string& nomFichier)
{
	// Créer un vecteur pour ajouter données
	vector<reservation> Reservations;

	// lire le fichier
	ifstream fichierReservation;
	fichierReservation.open(nomFichier, ios::in);

	// verifier que le fichier existe
	if (!fichierReservation.is_open())
	{
		cout << format("Erreur : impossible d'ouvrir le fichier {} en lecture.\n", nomFichier);
		return Reservations;
	}

	int compteurLigne = 0;
	string ligne;
	while (getline(fichierReservation, ligne))
	{
		++compteurLigne;
		// séparer chaque une des variables
		vector<string> tokens = split(ligne, ':');
		// verifier si il y a bien 2 varriable dans une ligne
		if (tokens.size() != 2)
		{
			cout << format("Erreur : Ligne {} - Nombre delimiteurs invalide: {} - {}\n", compteurLigne, tokens.size(), ligne);
			continue;
		}

		reservation reservationLivre;
		// verifer si les lignes de données sont bonnes
		if (!tryParseInt(tokens[0], reservationLivre.identifiantLivre))
		{
			cout << format("Erreur : Ligne {} - Identifiant livre '{}' invalide.\n", compteurLigne, tokens[0]);
			continue;
		}
		// todo refuser les membres avec nombres negatif
		if (!tryParseInt(tokens[1], reservationLivre.identifiantMembre))
		{
			cout << format("Erreur : Ligne {} - Identifiant membre '{}' invalide.\n", compteurLigne, tokens[1]);
			continue;
		}

		Reservations.push_back(reservationLivre);
	}

	return Reservations;
}

