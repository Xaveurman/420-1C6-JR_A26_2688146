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
vector<emprunt> lireFichierEmprunt(const string& nomFichier);
vector<livre> lireFichierLivre(const string& nomFichier);
vector<membre> lireFichierMembre(const string& nomFichier);
vector<reservation> lireFichierReservation(const string& nomFichier);


bool tryParseInt(const string& chaine, int& entier);
bool tryParseDouble(const string& chaine, double& nombreVirgule);

int main()
{

	setlocale(LC_ALL, "en_CA.UTF-8");

	// EMPRUNT LIVRE
	vector<emprunt> empruntLivre = lireFichierEmprunt(FICHIER_EMPRUNT_LECTURE);

	//for (size_t i = 0; i < empruntLivre.size(); i++)
	//{
	//	cout << format("[{}] - Id livre : {}, Id Membre : {}, Jour de l'emprunt : {}\n",
	//		i,
	//		empruntLivre[i].identifiantLivre,
	//		empruntLivre[i].identifiantMembre,
	//		empruntLivre[i].dateDebutEmprunt );
	//}



	// LIVRES DISPONIBLE
	vector<livre> infoLivre = lireFichierLivre(FICHIER_LIVRE_LECTURE);

	//for (size_t i = 0; i < infoLivre.size(); i++)
	//{
	//	cout << format("[{}] - Id livre : {}, nom du Livre : {}, auteur : {}, genre du livre : {}, date publication : {}, Nombre copie : {}\n",
	//		i,
	//		infoLivre[i].identifiantLivre,
	//		infoLivre[i].nomLivre,
	//		infoLivre[i].auteur,
	//		infoLivre[i].typeLivre,
	//		infoLivre[i].datePublication,
	//		infoLivre[i].nombreCopie);
	//}


	// Liste Membre
	vector<membre> listeMembre = lireFichierMembre(FICHIER_MEMBRE_LECTURE);

	//for (size_t i = 0; i < listeMembre.size(); i++)
	//{
	//	cout << format("[{}] - Id membre : {}, nom membre : {}, numero de telephone : {}, type membre : {}, amende : {:.2f}\n",
	//		i,
	//		listeMembre[i].identifiantMembre,
	//		listeMembre[i].nomMembre,
	//		listeMembre[i].numeroTelephone,
	//		listeMembre[i].typeMembre,
	//		listeMembre[i].amende);
	//}


	// reservatuion livre
	vector<reservation> reservationLivre = lireFichierReservation(FICHIER_RESERVATION_LECTURE);

	//for (size_t i = 0; i < reservationLivre.size(); i++)
	//{
	//	cout << format("[{}] - Identifiant membre : {}, identifiant Membre : {}\n",
	//		i,
	//		reservationLivre[i].identifiantLivre,
	//		reservationLivre[i].identifiantMembre);
	//
	//}

	bool doitRecommencerChoix = true;
	int save = 1;
	while (save != 0)
	{
		// affichage
		cout << "**************************************************************\n";
		cout << "*              Systeme de gestion de bibliotheque            *\n";
		cout << "*              Par Xavier Blanchette (2688146)               *\n";
		cout << "**************************************************************\n\n";

		cout << "Date : 2026 / 11 / 26 (Jour 330) # Programme débute toujours au jour 330\n\n";

		// Affichage des messages d’erreurs lors de la lecture des fichiers\n\n";

		cout << "Contenu de la Bibliotheque :\n";
		cout << format("- {} livres\n", infoLivre.size());
		cout << format("- {} membres\n", listeMembre.size());
		cout << format("- {} emprunts actifs\n", empruntLivre.size());
		cout << format("- {} reservations actives\n\n", reservationLivre.size());
		cout << format("- {}\n\n", infoLivre[0].nombreCopie);
		cout << format("- {}\n\n", infoLivre[0].nomLivre);

		cout << "-- - Menu principal-- -\n\n";

		cout << "1) Gestion des livres\n";
		cout << "2) Gestion des membres\n";
		cout << "3) Emprunts et reservations\n";
		cout << "4) Afficher rapport\n\n";

		cout << "0) Sauvegarder et quitter\n\n";

		cout << "Entrer votre choix :";
		int choix;
		cin >> choix;



		ofstream fichierEcriture;
		string nouveauLivre;
		int choixLivre = 0;

		while (doitRecommencerChoix == true)
		{

			switch (choix)
			{
			case 1:
				cout << "\n\n--- Gestion des livres---\n\n";

				cout << "1) Afficher tous les livres\n";
				cout << "2) Rechercher un livre\n";
				cout << "3) Modifier le nombre de copies d'un livre\n";
				cout << "4) Ajouter un livre\n";
				cout << "5) Supprimer un livre\n\n";

				cout << "0) Retourner au menu principal\n\n";

				cout << "Entrer votre choix :";
				int choix1;
				cin >> choix1;
				switch (choix1)
				{
				case 1:
					cout << "ID	 Titre				Auteur			      Genre		 Annee	    Copies\n";
					cout << "-----------------------------------------------------------------------------------------------------------\n";
					for (size_t i = 0; i < infoLivre.size(); i++) // énumérer tout les livres valide dans le terminal
						cout << format("{:<3}	{:<20}		{:<20}		{:<3}		{:<4}		{:<3}\n",

							infoLivre[i].identifiantLivre,
							infoLivre[i].nomLivre,
							infoLivre[i].auteur,
							infoLivre[i].typeLivre,
							infoLivre[i].datePublication,
							infoLivre[i].nombreCopie);
					doitRecommencerChoix = true;
					break;
				case 2:
				{

					cout << "\nEntrer le nom du livre a rechercher : ";

					// Vider le cin car sinon il lit genre \n
					cin.ignore();    

					// Enregistrer la ligne de texte dans variable recherche
					string recherche;
					getline(cin, recherche);  
					// Crée une boucle pour qu'il trouve plusieur livres
					bool trouve = false; 
					cout << "ID	 Titre				Auteur			      Genre		 Annee	    Copies\n";
					cout << "-----------------------------------------------------------------------------------------------------------\n";
					for (size_t i = 0; i < infoLivre.size(); i++)
					{
						// .find() recherche le nom parmi .nomLivre dans livres.txt
						// string::npos regarde si une position est bonne et valide la recherche 

						if (infoLivre[i].nomLivre.find(recherche) != string::npos)
						{
							cout << format("{:<3}	{:<20}		{:<20}		{:<3}		{:<4}		{:<3}\n",
								infoLivre[i].identifiantLivre,
								infoLivre[i].nomLivre,
								infoLivre[i].auteur,
								infoLivre[i].typeLivre,
								infoLivre[i].datePublication,
								infoLivre[i].nombreCopie);
							trouve = true;// boucle continue pour trouver les autre correct

						}
					}

					if (!trouve)
						cout << "\npas de livres trouver\n";

					break;
				}
				case 3:
				{
					cout << "Entrer l'ID du livre a modifier : ";
					int idRecherche;
					cin >> idRecherche;

					bool trouve = false;
					for (size_t i = 0; i < infoLivre.size(); i++)
					{
						if (infoLivre[i].identifiantLivre == idRecherche)
						{
							cout << "Entrer le nouveau nombre de copies : ";
							int nouveauNombre = 0;
							cin >> nouveauNombre;

							int ancienNombreCopie = 0;

							ancienNombreCopie = infoLivre[i].nombreCopie;

							infoLivre[i].nombreCopie = nouveauNombre;

							cout << format("Livre {} passe de {} a {} copies.\n", idRecherche, ancienNombreCopie, nouveauNombre);
							trouve = true;
							break;
						}
					}

					if (!trouve)
						cout << format("Erreur : le livre {} n'existe pas.\n", idRecherche);

					break;
				}
				doitRecommencerChoix = true;
				break;
				case 4:
					// Modifier le nombre de copie d'un livre
					fichierEcriture.open("livres.txt", ios::app);
					if (fichierEcriture.is_open()) {

						// Crée un id pour le nouveau livre
						cout << "Entrer l'id unique du nouveau livre : ";

						// TODO faire un while qui fait loperation jusqu'a se que sa marche 
						cin >> nouveauLivre;
						if (true)
						{
							fichierEcriture << nouveauLivre << ";";

							cout << "Entrer le nom du nouveau livre : ";
							cin >> nouveauLivre;
							if (true)
							{
								fichierEcriture << nouveauLivre << ";";

								cout << "Entrer le nom de l'auteur du nouveau livre : ";
								cin >> nouveauLivre;

								if (true)
								{
									fichierEcriture << nouveauLivre << ";";
									cout << "Entrer le genre du livre du nouveau livre : \n";
									cout << "Genres:\n";
									cout << "1) Roman\n";
									cout << "2) Policier\n";
									cout << "3) Science - fiction\n";
									cout << "4) Histoire\n";
									cout << "5) Jeunesse\n";
									cout << ":";
									cin >> choixLivre;
									switch (choixLivre)
									{
									case 1:
										fichierEcriture << choixLivre << ";";
										break;
									case 2:
										fichierEcriture << choixLivre << ";";
										break;
									case 3:
										fichierEcriture << choixLivre << ";";
										break;
									case 4:
										fichierEcriture << choixLivre << ";";
										break;
									case 5:
										fichierEcriture << choixLivre << ";";
										break;
									default:
										cout << "Non";
										break;
									}
									if (true)
									{

										cout << "Entrer l'année du nouveau livre : ";
										cin >> nouveauLivre;
									}
									else
									{
										cout << "Non";
									}
									if (true)
									{
										fichierEcriture << nouveauLivre << ";";
										cout << "Entrer le nombre d'exemplaire du nouveau livre : ";
										cin >> nouveauLivre;
										if (true)
										{
											fichierEcriture << nouveauLivre << ";\n";
										}
									}
									else
									{
										cout << "Non";
									}



								}
							}
							else
							{
								cout << "Non";
							}
						}
						else
						{
							cout << "Non";
						}
					}
					else
					{
						cout << "Non";
					}



					break;

				case 5:
				{
					cout << "Identifiant du livre : ";
					int idRecherche;
					cin >> idRecherche;

					bool trouve = false;
					for (size_t i = 0; i < infoLivre.size(); i++)
					{
						if (infoLivre[i].identifiantLivre == idRecherche)
						{
							cout << format("\nSupprimer le livre {} ? (O/N) : ", infoLivre[i].nomLivre);
							char confirmation;
							cin >> confirmation;

							if (confirmation == 'o' || confirmation == 'O')
							{

								infoLivre.erase(infoLivre.begin() + i);
								cout << "Livre supprimer\n";
							}
							else if (confirmation == 'n' || confirmation == 'N')
							{
								cout << "Suppression annulee\n";
							}
							else
							{
								cout << format("Erreur : choix {} invalide, la valeur doit etre 'O' ou 'N'.\n", confirmation);
							}

							trouve = true;
							break;
						}
					}

					if (!trouve)
						cout << "Erreur : le livre {} n'existe pas.\n", idRecherche;

					doitRecommencerChoix = true;
				}
				case 0:
					save = 0;
					doitRecommencerChoix = false;
					break;
					} // switch
	
				
				case 0:
					save = 1;
					doitRecommencerChoix = false;
					break;

			}
		}
	}
}
