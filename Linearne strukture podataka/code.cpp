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
 
int Pretraga_jednog(int key, int m, int* K, int k, int low = 0, int* brojac = nullptr) {
    if(K==nullptr){
        cout<<endl<<"Morate uneti niz!";
        return -1;
    }
	int high = k, t;
	if (brojac != nullptr) {
		(*brojac) = 1;
	}
	while (low <= high) {
		t = (high - low) / m;
		for (int i = 1; i <= m - 1; i++) {
			if (K[low + t * i] == key) {
				return (low + t * i);
			}
			else if (key < K[low + t * i]) {
				high = low + t * i - 1;
				if (i > 1) {
					low = low + t * (i - 1) + 1;
				}
				if (brojac != nullptr) {
					(*brojac)++;
				}
				break;
			}
			else if (i == m - 1) {
				low = low + t * (m - 1) + 1;
			}
			if (brojac != nullptr) {
				(*brojac)++;
			}
		}
	}
	cout << endl << "Nuspesna pretraga! ";
	return -1;
}
 
int* Pretraga_niza(int m, int* K, int k) {
    if(K==nullptr){
        cout<<endl<<"Morate uneti niz!";
        return nullptr;
    }
	int p, new_low = 0;
	cout << endl << "Unesite duzinu niza kljuceva koji se traze: ";
	cin >> p;
	if (p < 1) {
        cout << endl << "P mora biti 1 ili vece!";
        return nullptr;
    }
	int* P = Unos_rucno(p);
	int* Q = new int[p];
 
	for (int j = 0; j < p; j++) {
		Q[j] = new_low = Pretraga_jednog(P[j], m, K, k, new_low);
	}
    cout<<endl<<"Kljucevi se nalazi na mestima: ";
	for(int j=0;j<p;j++){
        cout<<Q[j]<<" ";
	}
	delete[] P;
	return Q;
}
 
void Evaluacija_jednog(int key, int* K, int k, int low = 0) {
    if(K==nullptr){
        cout<<endl<<"Morate uneti niz!";
        return;
    }
	int brojac, ukupno=0, brojeni = 0;
 
	for (int m = 2; m < 7; m++) {
		Pretraga_jednog(key, m, K, k, low, &brojac);
		cout << endl << "Za" << m << "-arno pretrazivanje broja " << key << " broj koraka je " << brojac;
		ukupno += brojac;
		brojeni++;
	}
	cout << endl << "Prosecan broj koraka pretrazivanja broja " << key << " je " << (float)ukupno / brojeni;
}
 
void Evaluacija_niza(int* K, int k) {
    if(K==nullptr){
        cout<<endl<<"Morate uneti niz!";
        return;
    }
	int p, new_low = 0;
	cout << endl << "Unesite duzinu niza kljuceva koji se traze: ";
	cin >> p;
	if (p < 1) {
        cout << endl << "P mora biti 1 ili vece!";
        return;
    }
	int* P = Unos_rucno(p);
	for (int i = 0; i < p; i++) {
		Evaluacija_jednog(P[i], K, k, new_low);
		new_low = Pretraga_jednog(P[i], 2, K, k, new_low);
		cout<<endl;
	}
	delete[] P;
}
 
 
int main() {
	system("color 0a");
	bool kraj = false;
	int k = 0;
	int* K=0;
 
	while (!kraj) {
		cout << endl << endl <<
			"1. Ispis niza\n"
			"2. Unos niza - rucno\n"
			"3. Unos niza - iz datoteke\n"
			"4. Unos niza - sa random brojevima\n"
			"5. Pretraga niza - na jedan kljuc\n"
			"6. Pretraga niza - na niz kljuceva\n"
			"7. Evaluacija performansi - na jedan kljuc\n"
			"8. Evaluacija performansi - na niz kljuceva\n"
			"0. Zavrsetak rada\n\n";
 
		int izbor;
		cin >> izbor;
 
		int key, m;
 
		switch (izbor) {
 
		case 1:
			Ispis(K, k);
			break;
 
		case 2:
			delete[] K;
			cout << endl << "Unesite broj clanova niza: ";
			cin >> k;
			if(k<1){
                cout<<endl<<"Duzina niza mora biti veca ili jednaka od 1!";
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
			if(k<1){
                cout<<endl<<"Duzina niza mora biti veca ili jednaka od 1!";
                continue;
			}
			cout << endl << "Unesite gornju i donju granicu niza: ";
			cin >> a >> b;
			K = Unos_random(k, a, b);
			break;
 
		case 5:
			cout << endl << "Unesite kljuc koji se trazi: ";
			cin >> key;
			cout << endl << "Unesite vrednost parametra m za m-arnu pretragu: ";
			cin >> m;
			if (m < 2) {
				cout << endl << "M mora biti 2 ili vece!";
				continue;
			}
			cout<<endl<<"Kljuc se nalazi na mestu: ";
			cout << Pretraga_jednog(key, m, K, k);
			break;
 
		case 6:
			cout << endl << "Unesite vrednost parametra m za m-arnu pretragu: ";
			cin >> m;
			if (m < 2) {
				cout << endl << "M mora biti 2 ili vece!";
				continue;
			}
			Pretraga_niza(m, K, k);
			break;
 
		case 7:
			while (true) {
				cout << endl << endl << "Unesite kljuc koji se trazi (-1 za izlaz): ";
				cin >> key;
				if (key == -1) {
					break;
				}
				else Evaluacija_jednog(key, K, k);
			}
			break;
 
		case 8:
			Evaluacija_niza(K, k);
			break;
 
		case 0:
			kraj = true;
			delete[] K;
			break;
 
		default:
			cout << endl << "Greska!\n";
			break;
		}
	}
 
	return 0;
}