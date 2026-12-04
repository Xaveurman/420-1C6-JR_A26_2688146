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
// 
vector<emprunt> lireFichierEmprunt(const string& nomFichier, int& compteurEmprunt);
vector<livre> lireFichierLivre(const string& nomFichier, int& compteurLivre);
vector<membre> lireFichierMembre(const string& nomFichier, int& compteurMembre);
vector<reservation> lireFichierReservation(const string& nomFichier, int& compteurReservation);

bool tryParseInt(const string& chaine, int& entier);
bool tryParseDouble(const string& chaine, double& nombreVirgule);

int main()
{
	setlocale(LC_ALL, "fr_CA.UTF-8");

	int compteurEmprunt = 0;
	int compteurLivre = 0;
	int compteurMembre = 0;
	int compteurReservation = 0;

	// EMPRUNT LIVRE
	vector<emprunt> empruntLivre = lireFichierEmprunt(FICHIER_EMPRUNT_LECTURE, compteurEmprunt);

	for (size_t i = 0; i < empruntLivre.size(); i++)
	{
		cout << format("[{}] - Id livre : {}, Id Membre : {}, Jour de l'emprunt : {}\n",
			i,
			empruntLivre[i].identifiantLivre,
			empruntLivre[i].identifiantMembre,
			empruntLivre[i].dateDebutEmprunt );
	}



	// LIVRES DISPONIBLE
	vector<livre> infoLivre = lireFichierLivre(FICHIER_LIVRE_LECTURE, compteurLivre);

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

	
	// Liste Membre
	vector<membre> listeMembre = lireFichierMembre(FICHIER_MEMBRE_LECTURE, compteurMembre);

	for (size_t i = 0; i < listeMembre.size(); i++)
	{
		cout << format("[{}] - Id membre : {}, nom membre : {}, numero de telephone : {}, type membre : {}, amende : {:.2f}\n",
			i,
			listeMembre[i].identifiantMembre,
			listeMembre[i].nomMembre,
			listeMembre[i].numeroTelephone,
			listeMembre[i].typeMembre,
			listeMembre[i].amende);
	}

	
	// reservatuion livre
	vector<reservation> reservationLivre = lireFichierReservation(FICHIER_RESERVATION_LECTURE, compteurReservation);

	for (size_t i = 0; i < reservationLivre.size(); i++)
	{
		cout << format("[{}] - Identifiant membre : {}, identifiant Membre : {}\n",
			i,
			reservationLivre[i].identifiantLivre,
			reservationLivre[i].identifiantMembre);

	}

	// affichage
	cout << "**************************************************************\n";
	cout << "*              Systeme de gestion de bibliotheque            *\n";
	cout << "*              Par Xavier Blanchette (2688146)               *\n";
	cout << "**************************************************************\n\n";

	cout << "Date : 2026 / 11 / 26 (Jour 330) # Programme débute toujours au jour 330\n\n";

		// Affichage des messages d’erreurs lors de la lecture des fichiers\n\n";

	cout << "Contenu de la Bibliotheque :\n";
	cout << format("- {} livres\n", compteurLivre);
	cout << format("- {} membres\n", compteurMembre);
	cout << format("- {} emprunts actifs\n", compteurEmprunt);
	cout << format("- {} reservations actives\n\n",compteurReservation);

	cout << "-- - Menu principal-- -\n\n";

	cout << "1) Gestion des livres\n";
	cout << "2) Gestion des membres\n";
	cout << "3) Emprunts et reservations\n\n";

	cout << "0) Sauvegarder et quitter\n\n";

	cout << "Entrer votre choix :";


}
// lire le fichier emprunts.txt
vector<emprunt> lireFichierEmprunt(const string& nomFichier, int& compteurEmprunt)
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

		// compter le nombre de fois que une ligne d'emprunt de livre est bonne 
		compteurEmprunt += 1;
		Emprunts.push_back(empruntLivre);
	}

	return Emprunts;
}
// lire fichier livres.txt
vector<livre> lireFichierLivre(const string& nomFichier, int& compteurLivre)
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
			// compter le nombre de fois que une ligne de livre est bonne 
			compteurLivre += 1;
		livres.push_back(infoLivre);
	}

	return livres;
}
// lire fichier membres.csv
vector<membre> lireFichierMembre(const string& nomFichier, int& compteurMembre)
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
		// compter le nombre de fois que une ligne de membres est bonne 
		compteurMembre += 1;
		membreinfo.push_back(listeMembre);
	}

	return membreinfo;
}
// lire fichier reservations.txt
vector<reservation> lireFichierReservation(const string& nomFichier, int& compteurReservation)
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

		if (!tryParseInt(tokens[1], reservationLivre.identifiantMembre))
		{
			cout << format("Erreur : Ligne {} - Identifiant membre '{}' invalide.\n", compteurLigne, tokens[1]);
			continue;
		}
		// compter le nombre de fois que une ligne de reservations est bonne 
		compteurReservation += 1;
		Reservations.push_back(reservationLivre);
	}

	return Reservations;
}



//		bool tryParseInt(const string& chaine, int& entier)
//		{
//			try
//			{
//				if (!chaine.empty())
//				{
//					size_t indexConversion = 0;
//					int entierTemporaire = stoi(chaine, &indexConversion);
//		
//					// Vérifier si toute la chaîne a été convertie
//					if (indexConversion == chaine.size())
//					{
//						entier = entierTemporaire;
//						return true;
//					}
//				}
//			}
//			catch (const exception&) {}
//		
//			return false;
//		}
//		// esseyer de faire marcher les amande
//		bool tryParseDouble(const string& chaine, double& nombreVirgule)
//		{
//			try
//			{
//				if (!chaine.empty())
//				{
//					size_t indexConversion = 0;
//					double nombreVirguleTemporaire = stod(chaine, &indexConversion);
//		
//					// Vérifier si toute la chaîne a été convertie
//					if (indexConversion == chaine.size())
//					{
//						nombreVirgule = nombreVirguleTemporaire;
//						return true;
//					}
//				}
//			}
//			catch (const exception&) {}
//		
//			return false;
//		}
