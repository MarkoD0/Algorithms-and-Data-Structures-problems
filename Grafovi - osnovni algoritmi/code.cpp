#include <iostream>
using namespace std;

class Graf {
private:

	int a;
	bool** b;

	void Obrisi() {
		for (int i = 0; i < a; i++) {
			delete b[i];
		}
		delete b;
		b = nullptr;
	}

public:

	Graf(int n) {

		a = n;
		if (a == 0) {
			b = nullptr;
			cout << "\nGreska, graf je prazan!\n";
			return;
		}
		b = new bool* [a];
		for (int i = 0; i < a; i++) {
			b[i] = new bool[a];
			for (int j = 0; j < a; j++)
				b[i][j] = false;
		}
	}

	Graf(const Graf& g) {

		a = g.a;
		b = new bool* [a];
		for (int i = 0; i < a; i++) {
			b[i] = new bool[a];
			for (int j = 0; j < a; j++)
				b[i][j] = g.b[i][j];
		}
	}

	void Dodavanje_Cvora() {

		a++;

		if (a == 1) {
			b = new bool* [1];
			*b = new bool[1];
			**b = false;
			return;
		}

		bool** pom = new bool* [a];
		for (int i = 0; i < a - 1; i++) {
			pom[i] = new bool[a];
			for (int j = 0; j < a - 1; j++) {
				pom[i][j] = b[i][j];
			}
			pom[i][a - 1] = false;
		}
		pom[a - 1] = new bool[a];
		for (int j = 0; j < a; j++) {
			pom[a - 1][j] = false;
		}

		a--;
		Obrisi();
		a++;
		b = pom;
		pom = nullptr;
	}

	void Brisanje_Cvora(int cv) {

		a--;
		cv--;

		bool** pom;

		if (a <= 0) {
			cout << "\nGraf nema ni jedan cvor\n";
			return;
		}

		pom = new bool* [a];
		for (int i = 0; i < a; i++) {
			pom[i] = new bool[a];
			for (int j = 0; j < a; j++)
				pom[i][j] = false;
		}

		for (int i = 0; i < cv; i++) {
			for (int j = 0; j < cv; j++) {
				pom[i][j] = b[i][j];
			}
			for (int j = cv + 1; j < a; j++) {
				pom[i][j - 1] = b[i][j];
			}
		}
		for (int i = cv + 1; i < a; i++) {
			for (int j = 0; j < cv; j++) {
				pom[i][j] = b[i][j];
			}
			for (int j = cv + 1; j < a; j++) {
				pom[i][j - 1] = b[i][j];
			}
		}

		a++;
		Obrisi();
		a--;
		b = pom;
		pom = nullptr;
	}

	void Dodavanje_Grane(int cv1, int cv2) {

		if (a == 0) {
			cout << "\nGreska!\n";
			return;
		}
		if (cv1 > a || cv2 > a) {
			cout << "\nGreska!\n";
			return;
		}
		b[cv1 - 1][cv2 - 1] = true;
		b[cv2 - 1][cv1 - 1] = true;
	}

	void Brisanje_Grane(int cv1, int cv2) {

		if (a == 0) {
			cout << "\nGreska!\n";
			return;
		}
		if (cv1 > a || cv2 > a) {
			cout << "\nGreska!\n";
			return;
		}
		b[cv1 - 1][cv2 - 1] = false;
		b[cv2 - 1][cv1 - 1] = false;
	}

	void Pisi() {
		if (a == 0) {
			cout << "\nGraf nema ni jedan cvor\n";
			return;
		}
		for (int i = 0; i < a; i++) {
			for (int j = 0; j < a; j++) {
				cout << b[i][j] << " ";
			}
			cout << "\n";
		}
	}

	void Obrisi_Graf() {

		Obrisi();
		a = 0;
	}

	~Graf() {

		Obrisi_Graf();
	}

};



int main() {
	system("color 0a");

	bool kraj = false;

	Graf* g;
	g = new Graf(0);

	while (!kraj) {
		cout << "\n1. Kreiranje prazne strukture podataka za graf zadatih dimenzija\n"
			"2. Dodavanje cvora u graf\n"
			"3. Uklanjanje cvora iz grafa\n"
			"4. Dodavanje grane izmedju 2 cvora u grafu\n"
			"5. Uklanjanje grane izmedju 2 cvora u grafu\n"
			"6. Ispis matricne reprezentacije grafa\n"
			"7. Brisanje grafa iz memorije\n"
			"0. Zavrsetak rada\n\n"
			"Vas izobr? ";

		int izbor;
		cin >> izbor;

		switch (izbor) {

		case 1:
			delete g;
			cout << "\nDimenzije grafa su? \n";
			int k;
			cin >> k;
			if (k > 0) {
				g = new Graf(k);
			}
			else {
				cout << "\nGreska!\n" << endl;
			}
			break;

		case 2:
			g->Dodavanje_Cvora();
			break;

		case 3:
			cout << "\nOdaberite koji se cvor po redu brise: \n";
			int cv;
			cin >> cv;
			g->Brisanje_Cvora(cv);
			break;

		case 4:
			int cv1, cv2;

			cout << "\nUnesite cvorove izmedju kojih zelite da dodate granu:\n";

			cout << "\nCvor1: ";
			cin >> cv1;

			cout << "\nCvor2: ";
			cin >> cv2;

			g->Dodavanje_Grane(cv1, cv2);
			break;

		case 5:
			cout << "\nUnesite cvorove izmedju kojih zelite da uklonite granu:\n";

			cout << "\nCvor1: ";
			cin >> cv1;

			cout << "\nCvor2: ";
			cin >> cv2;

			g->Brisanje_Grane(cv1, cv2);
			break;

		case 6:
			g->Pisi();
			break;

		case 7:
			g->Obrisi_Graf();
			cout << "\nObrisana je matrica\n";
			break;

		case 0:
			kraj = true;
			break;

		default:
			cout << "\nGreska!\n" << endl;
			break;
		}
	}

}