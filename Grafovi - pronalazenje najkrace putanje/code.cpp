#include <iostream>
#include <queue>
#include <vector>
#include <time.h>
using namespace std;

class Graf {
private:

	int a;
	float** b;


public:

	Graf(int n) {

		a = n;
		if (a == 0) {
			b = nullptr;
			cout << "\nGreska, nema ni jedne kljucne lokacije!\n";
			return;
		}

		b = new float* [a];
		for (int i = 0; i < a; i++) {
			b[i] = new float[a];
			for (int j = 0; j < a; j++)
				b[i][j] = 0;
		}
	}

	int br_cvorova()const { 
		return a;
	}

	float dohv_granu(int cv1, int cv2) {
		if (b[cv1][cv2] > 0)return b[cv1][cv2];
		return 0;
	}
	
	Graf(const Graf& g) {

		a = g.a;
		b = new float* [a];
		for (int i = 0; i < a; i++) {
			b[i] = new float[a];
			for (int j = 0; j < a; j++)
				b[i][j] = g.b[i][j];
		}
	}

	void Dodavanje_Grane(int cv1, int cv2, float cena) {

	if (cv1 > a || cv2 > a) {
		cout << "\nGreska!\n";
		return;
	}

		b[cv1 - 1][cv2 - 1] = cena;
		b[cv2 - 1][cv1 - 1] = cena;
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



	~Graf() {
		for (int i = 0; i < a; i++) {
			delete b[i];
		}
		delete b;
		b = nullptr;
	}


	//naglasavam da sam metode prim i dijkstra napisao uz pomoc privatnog profesora

	double prim() {
		int cnt = 0;
		priority_queue <   pair<int, int>, vector<pair<int, int>>, std::greater<pair<int, int>>   > q;
		srand(time(NULL));
		q.push({ 0,rand() % a });

		bool* visited = new bool[a];

		for (int i = 0; i < a; i++) {
			visited[i] = false;
		}

		double suma = 0;

		while (1){
			int pos = q.top().second;
			int trenutnaCena = q.top().first;
			suma += trenutnaCena;
			q.pop();
			cout <<"cvorovi su uvezani u minimum:  "<< pos+1 << " ";
			cnt++;

			if (cnt == a)
				break;

			visited[pos] = true;

			for (int i = 0; i < a; i++) {
				if (i != pos) {
					if (b[pos][i] != 0) {
						if (visited[i] == false) {
							q.push({ b[pos][i],i });
						}
					}
				}
			}
		}
		delete visited;
		return suma;
	}


	void dijkstra(int pocetak, int kraj) {
		priority_queue <   pair<int, int>, vector<pair<int, int>>, std::greater<pair<int, int>>   > q;

		int put[1000];
		bool visited[1000];
		int roditelj[1000];
		for (int i = 0; i <= a; i++) {
			put[i] = 1000000000;
			visited[i] = false;
			roditelj[i] = -1;
		}

		int brNenapravljenihPuteva = 0;



		put[pocetak] = 0;
		q.push({ 0,pocetak });

		int cenaUkupna = 0;

		cout << "Najkraci put od " << pocetak + 1 << " do " << kraj + 1 << " je:\n";
		while (!q.empty()) {
			int lokacija = q.top().second;
			int trenutnaCena = q.top().first;
			q.pop();

			if (lokacija >= 1e9) {
				brNenapravljenihPuteva++;
				lokacija -= 1e9;
			}

			cenaUkupna += trenutnaCena;


			visited[lokacija] = true;

			if (lokacija == kraj)
				break;

			for (int i = 0; i < a; i++) {
				if (i != lokacija) {
					if (visited[i] == false) {
						if (b[lokacija][i] == 0)
							continue;

						int cena = b[lokacija][i];
						int novaLok = i;
						if (cena < 0) {
							cena *= -1;
							novaLok += 1e9;
						}
						if (cena + trenutnaCena < put[i]) {
							roditelj[i] = lokacija;
							put[i] = cena + trenutnaCena;
							q.push({ trenutnaCena + cena,novaLok });
						}
					}
				}
			}
		}

		int k = kraj;
		int niz[1000];
		int brPuteva = 0;
		while (roditelj[k] != -1) {
			niz[brPuteva] = roditelj[k];
			brPuteva++;
			k = roditelj[k];
		}

		for (int i = brPuteva - 1; i >= 0; i--) {
			cout << niz[i] + 1 << " - ";
		}
		cout << kraj + 1 << "\n";

		cout << " duzina je: " << put[kraj] << ", a broj nenapravljenih puteva je: " << brNenapravljenihPuteva;
		cout << "\n\n";

	}

	void najkraciPutevi() {
		int pocetak;
		cout << "Unesite pocetni cvor:\n";
		cin >> pocetak;
		pocetak--;

		for (int i = 0; i < a; i++) {
			if (i != pocetak) {
				dijkstra(pocetak, i);
			}
		}
	}

};


int main() {
	system("color 0a");

	Graf* g = nullptr;



	cout << "broj kljucnih lokacija u gradu je?\n ";
	int k;
	cin >> k;
	if (k > 0) {
		g = new Graf(k);
	}
	else {
		cout << "\ngreska!\n" << endl;
	}


	bool kraj = false;

	while (!kraj) {

		cout << "\n\n1. stvaranje i ispis metroa\n"
			"2. pronalazenje najkrace rute za vatrogasna kola\n"
			"0. zavrsetak rada\n\n"
			"vas izobr? ";

		int izbor;
		cin >> izbor;
		bool pom;


		switch (izbor) {

		case 1:
			cout << "\nUnesite izmedju koje 2 lokacije je moguca izgradnja metroa, kao i cenu (ukoliko je izgradja moguca):";
			int cv1, cv2;
			pom = true;
			float cena;

			while (pom != false) {

					cout << "\nlokacija 1: ";
					cin >> cv1;

					cout << "\nlokacija 2: ";
					cin >> cv2;

					cout << "\ncena izgradje: ";
					cin >> cena;
					g->Dodavanje_Grane(cv1, cv2, cena);


				cout << "\nukoliko zelite da prekinete unos otkucajte '0', ako zelite da nastavite otkucajte '1': ";
				cin >> pom;
				cout << endl;
			}
			cout << "\nispis matricne reprezentacije grafa:\n";
			g->Pisi();

			cout << "\nminimalna cena potrebana za izgradju metro zeleznice tako da povezuje sve ucitane tacke je:\n";
			cout << g->prim();
			break;


		case 2:
			cout << "\nUnesite izmedju koje 2 lokacije postoji put ili moze da se izgradi put, kao i duzinu puta :";
			pom = true;
			bool postoji;

			while (pom != false) {

					cout << "\nlokacija 1: ";
					cin >> cv1;

					cout << "\nlokacija 2: ";
					cin >> cv2;

					cout << "\ncena izgradje: ";
					cin >> cena;

					cout << "\n(1 za postoji, 0 za ne postoji)da li je put izgradjen ili ne: ";
					cin >> postoji;

					if (postoji == 0)
						cena *= -1;

					g->Dodavanje_Grane(cv1, cv2, cena);


				cout << "\nukoliko zelite da prekinete unos otkucajte '0', ako zelite da nastavite otkucajte '1': ";
				cin >> pom;
				cout << endl;
			}

			cout << "\nispis matricne reprezentacije grafa:\n";
			g->Pisi();

			g->najkraciPutevi();
			break;


		case 0:
			kraj = true;
			break;


		default:
			cout << "\ngreska!\n" << endl;
			break;
		}
	}
}