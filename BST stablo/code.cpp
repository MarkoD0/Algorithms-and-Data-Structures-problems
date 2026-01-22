#include <iostream>
#include <random>
#include <cstdlib>
#include <fstream>
#include <ctime>

using namespace std;


void Ispis(int* K, int k) {
	if (k == 0) {
		cout << endl << "Greska ne postoji niz!";
		return;
	}
	else {
		cout << endl;
		for (int i = 0; i < k; i++) {
			cout << K[i] << " ";
		}
	}
}

int* Unos_rucno(int k) {
	int* K = new int[k];
	cout << endl << "Unesite niz od " << k << " brojeva: \n";
	for (int i = 0; i < k; i++) {
		cin >> K[i];
	}
	return K;
}

int* Unos_datoteka(int& k) {
	ifstream myfile("K.txt");
	int broj;
	k = 0;
	if (myfile.is_open()) {
		while (!myfile.eof()) {
			myfile >> broj;
			k++;
		}
	}
	else {
		cout << endl << "Nije pronadjen fajl!\n(Datoteka mora da se zove 'K'!)";
		return nullptr;
	}

	myfile.clear();
	myfile.seekg(0);

	int* K = new int[k];
	k = 0;
	if (myfile.is_open()) {
		while (!myfile.eof()) {
			myfile >> broj;
			K[k] = broj;
			k++;
		}
		myfile.close();
	}
	return K;
}

int* Unos_random(int k, int a, int b) {
	//srand(time(0));
	int* K = new int[k];
	if ((b - a) < k) {
		cout << endl << "Opseg mora biti veci od broja kljuceva!";
		return nullptr;
	}
	for (int i = 0; i < k; i++) {
		K[i] = (a + (rand() % (b - a + 1)));
	}
	for (int i = 0; i < k; i++) {
		for (int j = i + 1; j < k; j++) {
			if (K[i] > K[j]) {
				int temp = K[i];
				K[i] = K[j];
				K[j] = temp;
			}
		}
	}
	return K;
}




typedef struct Cvor {
	int broj;
	struct Cvor* otac;
	struct Cvor* desni;
	struct Cvor* levi;
} Cvor;


void Obrisi_Stablo(Cvor** s) {
	if (*s == nullptr) {
		return;
	}
	Obrisi_Stablo(&(*s)->levi);
	Obrisi_Stablo(&(*s)->desni);
	free(*s);
	*s = nullptr;
}


Cvor* Novi_Cvor(int broj) {
	Cvor* novi = new Cvor;
	if (novi == nullptr) {
		cout << endl << "Neuspela alokacija memorije!";
		exit(1);
	}
	novi->broj = broj;
	novi->levi = nullptr;
	novi->desni = nullptr;

	return novi;
}

void Dodaj_Broj(Cvor** s, int broj) {
	if (*s == nullptr) {
		Cvor* novi = Novi_Cvor(broj);
		*s = novi;
		return;
	}
	if ((*s)->broj >= broj) {
		Dodaj_Broj(&(*s)->levi, broj);
	}
	else if ((*s)->broj < broj) {
		Dodaj_Broj(&(*s)->desni, broj);
	}
	return;
}


/*void NizUStablo(Cvor** s, int* K, int k) {

	int mid = k / 2;
	int levo = mid - 1;
	int desno = mid + 1;

	Dodaj_Broj(s, K[mid]);

	while (desno < k) {
		Dodaj_Broj(s, K[levo]);
		Dodaj_Broj(s, K[desno]);
		levo--;
		desno++;
	}

	if (k % 2 == 0) {
		Dodaj_Broj(s, K[levo]);
	}
}*/
Cvor* NizUStablo(Cvor** s, int* K, int high, int low = 0) {
	int mid;
	if (low <= high) {
		mid = (low + high) / 2;
		Dodaj_Broj(s, K[mid]);
		(*s)->levi = NizUStablo(&(*s)->levi, K, mid - 1, low);
		(*s)->desni = NizUStablo(&(*s)->desni, K, high, mid + 1);
		return (*s);
	}
	else return nullptr;
}


int Nadji_Broj(Cvor** s, int broj, int* brKoraka) {
	(*brKoraka)++;

	if (*s == nullptr) {
		return 0;
	}
	if ((*s)->broj == broj) {
		return 1;
	}
	if ((*s)->broj >= broj) {
		return Nadji_Broj(&(*s)->levi, broj, brKoraka);
	}
	else {
		return Nadji_Broj(&(*s)->desni, broj, brKoraka);
	}
}



void IspisStablo(Cvor* root, int razmak = 0) {
	if (root == nullptr) {
		return;
	}

	razmak += 10;

	IspisStablo(root->desni, razmak);

	cout << endl;
	for (int i = 10; i < razmak; i++)
		cout << " ";
	cout << root->broj << endl;

	IspisStablo(root->levi, razmak);
}



int main() {
	system("color 0A");

	int key, broj, brKoraka = 0, d = 0, UkupnoKoraka = 0;
	bool kraj = false;
	int k = 0;
	Cvor* s = nullptr;
	int* K = nullptr;
	int* P = nullptr;

	while (!kraj) {
		cout << endl << endl <<
			"1. Ispis niza\n"
			"2. Unos niza - rucno\n"
			"3. Unos niza - iz datoteke\n"
			"4. Unos niza - sa random brojevima\n"
			"5. Formiranje stabla na osnovu unetog niza\n"
			"6. Umetanje novog kljuca\n"
			"7. Pretraga stabla na zadatki kljuc\n"
			"8. Formatiran ispis stabla\n"
			"9. Evaluacija niza kljuceva\n"
			"10. Brisanje stabla iz memorije\n"
			"0. Zavrsetak rada\n\n";

		int izbor;
		cin >> izbor;

		switch (izbor) {

		case 1:
			Ispis(K, k);
			break;

		case 2:
			delete[] K;
			cout << endl << "Unesite broj clanova niza: ";
			cin >> k;
			if (k < 1) {
				cout << endl << "Duzina niza mora biti veca ili jednaka od 1!";
				continue;
			}
			K = Unos_rucno(k);
			break;

		case 3:
			delete[] K;
			K = Unos_datoteka(k);
			break;

		case 4:
			delete[] K;
			int a, b;
			cout << endl << "Unesite broj clanova niza: ";
			cin >> k;
			if (k < 1) {
				cout << endl << "Duzina niza mora biti veca ili jednaka od 1!";
				continue;
			}
			cout << endl << "Unesite gornju i donju granicu niza: ";
			cin >> a >> b;
			K = Unos_random(k, a, b);
			break;

		case 5:
			if (K == nullptr) {
				cout << endl << "Mora postojati niz!";
				continue;
			}
			NizUStablo(&s, K, k-1);
			break;

		case 6:
			cout << endl << "unesite kljuc koji zelite da dodate: ";
			cin >> key;
			Dodaj_Broj(&s, key);
			break;

		case 7:
			cout << endl << "Unesite broj za koji zelite da proverite jel postoji u stablu: ";
			cin >> broj;
			cout << endl << "Broj " << broj;
			Nadji_Broj(&s, broj, &brKoraka) ? cout << " postoji" : cout << " ne postoji";
			cout << " u stablu.";
			break;

		case 8:
			cout << endl;
			IspisStablo(s);
			break;

		case 9:
			if (s == nullptr) {
				cout << endl << "Niz mora da postoji!";
				continue;
			}
			UkupnoKoraka = 0;
			d = 0;
			cout << endl << "Unesite duzinu niza kljuceva koji se traze: ";
			cin >> d;
			if (d < 1) {
				cout << endl << "P mora biti 1 ili vece!";
				continue;
			}
			P = Unos_rucno(d);
			for (int i = 0; i < d; i++) {
				brKoraka = 0;
				Nadji_Broj(&s, P[i], &brKoraka);
				UkupnoKoraka += brKoraka;
				cout << endl << "Broj koraka za pronalaznje broja " << P[i] << " je " << brKoraka;
			}
			cout << endl << "Prosecan broj koraka je : " << (float)UkupnoKoraka / d;
			delete[] P;
			break;

		case 10:
			Obrisi_Stablo(&s);
			break;

		case 0:
			kraj = true;
			Obrisi_Stablo(&s);
			delete[] K;
			break;

		default:
			cout << endl << "Greska!\n";
			break;
		}
	}

	return 0;
}
