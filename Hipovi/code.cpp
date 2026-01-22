#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>
#include <ctime>
#include <random>
#include <iomanip>
using namespace std;
using namespace std::chrono;

class DaryMinHeap {
private:
    int* heap; // Pokazivac na niz koji cuva heap
    int size; // Broj elemenata u heap-u
    int capacity; // Kapacitet niza
    int d; // D-arnost heap-a

    // Siftuje element na zadatoj poziciji (u nizu) dole u heap-u
    void Sift_Down(int position, int& steps) {
        while (position < size) {
            int child = position * d + 1;
            if (child >= size) {
                break;
            }
            int minChild = child;
            for (int i = child + 1; i < child + d && i < size; i++) {
                if (heap[i] < heap[minChild]) {
                    minChild = i;
                }
            }
            if (heap[minChild] < heap[position]) {
                int heap_tmp = heap[position];
                heap[position] = heap[minChild];
                heap[minChild] = heap_tmp;
                
                steps++;
                position = minChild;
            }
            else { break; }
        }
    }
    
public:
    // Konstruktor
    DaryMinHeap(int d) {
        Init(d);
    }
    
	// Stvara novi prazan heap sa d-arnoscu d
    void Init(int D) {
        d = D;
        size = 0;
        capacity = 10;
        heap = new int[capacity];
    }

    void Add(int key, int& steps) {
        // Provera da li je kapacitet popunjen i ako jeste povecava se kapacitet
        if (size == capacity) {
            int* newHeap = new int[capacity + capacity];
            for (int i = 0; i < size; i++) {
                newHeap[i] = heap[i];
            }
            delete[] heap;
            heap = newHeap;
            capacity += capacity;
        }

        // Dodaje novi element na kraj heap-a
        heap[size] = key;
        int position = size;

        // Siftuje element gore u heap-u
        while (position > 0) {
            int parent = (1 + position - 2) / d;
            if (heap[parent] > heap[position]) {
                int heap_tmp = heap[position];
                heap[position] = heap[parent];
                heap[parent] = heap_tmp;

                steps++;
                position = parent;
            }
            else { break; }
        }
        size++;
    }

    // Dodaje elemente u heap iz datoteke
    void Add_from_txt(string datoteka, int& steps) {
        // Citanje iz datoteke
        int key;
        ifstream MyFile(datoteka);
        if (MyFile.is_open()) {
            while (MyFile >> key) {
                Add(key, steps);
            }
            MyFile.close();
        }
        else {
            cout << "Nije pronadjen fajl! (Datoteka mora da ima odgovarajuce ime)";
        }
    }

    // Vraca najmanji element iz heap-a
    int Get_min() {
        if (size == 0) {
            cout << "Greska!: heap je prazan" << endl;
            return -1;
        }
        return heap[0];
    }

	// Brise i vraca najmanji element iz heap-a
    int Delete_min(int& steps) {
        if (size == 0) {
            cout << "Greska!: heap je prazan" << endl;
            return -1;
        }
        int min = heap[0];
        // Zameni element sa zadnjim elementom u heap-u i obrisi zadnji element
        heap[0] = heap[size - 1];
        size--;
        // Vratiti heap svojstvo
        Sift_Down(0, steps);
        return min;
    }

    // Brise element sa zadate pozicije (u nizu) iz heap-a
    void Delete_key_from_index(int index, int& steps) {
        if (index < 0 || index >= size) {
            cout << "Greska!: nedozvoljeni index" << endl;
            return;
        }
        // Zameni element sa zadnjim elementom u heap-u i obrisi zadnji element
        heap[index] = heap[size - 1];
        size--;
        // Vratiti heap svojstvo
        Sift_Down(index, steps);
    }

	// Nalazi indeks trazenog elementa (u nizu)
    int Find_key(int key) {
        int index = -1;
        for (int i = 0; i < size; i++) {
            if (heap[i] == key) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            cout << "Greska!: element sa zadatim kljucem nije nadjen u heap-u" << endl;
            return -1;
        }
        return index;
    }
	// Brise element sa zadatim kljucem iz heap-a
    void Delete_key_by_value(int key, int& steps) {
        int index = Find_key(key);
        if (index == -1) {
            return;
        }
		// Zameni element sa zadnjim elementom u heap-u i obrisi zadnji element
        heap[index] = heap[size - 1];
        size--;
		// Vratiti heap svojstvo
        Sift_Down(index, steps);
    }
    
	// Konvertuje heap u novi heap sa d-arnoscu d
    void Conver_into_new_dary(int newD, int& steps) {
        d = newD;
        for (int i = size / 2; i >= 0; i--) {
            Sift_Down(i, steps);
        }
    }
    
	// Spaja trenutni heap sa zadatim heap-om
    void Merge_heaps(DaryMinHeap& h, int& steps) {
        for (int i = 0; i < h.size; i++) {
            Add(h.heap[i], steps);
        }
    }
    
	// Pise heap kao niz
    void Print_heap_as_array() {
        cout << "\x1b[94m";
        
        cout << "--- ";
        for (int i = 0; i < size; i++) {
            cout << heap[i];
            if (i < size - 1) {
                cout << ", ";
            }
        }
        cout << " ---" << endl;
    }
    
    // Pise heap kao d-arno stablo formatirano samo za male velicine heapova (do depth = 2)
    void Print_heap_formated_likeInBook_for_small_heaps() {
        cout << "\x1b[94m";
        
        int spaces = 100;
        int row = 1;
        int count = 0;
        for (int i = 0; i < size; i++) {           
            cout << setw(spaces / (row + 1)) << heap[i];
            count++;
            if (count % d == 0) {
                cout << "   ";
            }
            if (count == row) {
                cout << endl;
                row *= d;
                count = 0;
            }
        }
        cout << endl;
    }   
    
	// Pise heap kao d-arno stablo formatirano ali obrnuto  sigurno tacno
    void Print_heap_formated(int index = 0, int level = 0) const {
        cout << "\x1b[94m";
        
        if (index >= size) {
            return;
        }    
        for (int i = d - 1; i >= 0; i--) {
            Print_heap_formated(index * d + i + 1, level + 1);
        }
        for (int i = 0; i < level; i++) {
            cout << "  ";
        }
        cout << heap[index] << endl;        
    }
    
    // Pise heap kao d-arno stablo formatirano
    void Print_heap_formated2() const {
        cout << "\x1b[94m";
        
        if (size == 0)
            return;

        // Napravi stack
        int* stack = new int[size];
        int head = 0;

        // Stavi root na stack
        stack[head] = 0;
        head += 1;

        while (head > 0) {
			// index - Index noda u nizu heap
            // order - isto sto i d
            // depth - dubina indexa    (order^{depth + 1} - 1) / (order - 1) = index
            // horiz - lokacija noda u indexu   (index - (order^{depth} - 1) / (order - 1))
            
			// Uzmi element sa vrha stack-a
            head -= 1;
            int index = stack[head];
            int order = d;
            int depth = (int)(log(index * (order - 1) + 1) / log(order));
            int horiz = index - (int)((pow(order, depth) - 1) / (order - 1));

            // Stampaj
            int key = heap[index];
            for (int i = 0; i < depth; i++)
                cout << "  ";
            cout << key << endl;

			// Dodaj decu na stack
            // ChildIndex - Idi level dublje i add `order * horizontal`
            int childIndex = order * horiz + (int)((pow(order, depth + 1) - 1) / (order - 1));
            for (int i = order - 1; i >= 0; i--) {
                if (childIndex + i >= size)
                    continue;
                stack[head] = childIndex + i;
                head += 1;
            }
        }
        delete[] stack;
    }

    // Preklopljeni operator << za ispisivanje heap-a kao d-arnog stabla
    friend ostream& operator<<(ostream& os, const DaryMinHeap& h) {
        h.Print_heap_formated2();
        return os;
    }
    
	// Vraca da li je heap prazan
	bool Is_empty() {
		if (size == 0) { return true; }
		return false;
	}
    
	// Obrisi heap
    void Delete_heap() {
        delete[] heap;
        heap = nullptr;
        size = 0;
        d = 0;
        capacity = 0;
    }
    
    // Vraca heap kao niz
    int* Get_heap() const {
        int* arr_heap = new int[size];
        for (int i = 0; i < size; i++) {
            arr_heap[i] = heap[i];
        }
        return arr_heap;
    }
    
	// Vraca broj elemenata u heap-u
    int Get_size() const { return size; }
    
	// Vraca d-arnost heap-a
    int Get_d() const { return d; }
    
	// Vraca kapacitet heap-a
	int Get_capacity() const { return capacity; }
};

bool Check_if_heap_exists(DaryMinHeap& h) {
	if (h.Get_capacity() == 0) {
		cout << "Greska!: heap ne postoji, prvo morate napraviti heap" << endl;
		return false;
	}
    return true;
}

int main() {
    
    /*
    int steps = 0;
    DaryMinHeap heap(3);
    for (int i = 0; i < 25; i++) {
        heap.Add(i, steps);
    }
	heap.Print_heap_as_array();
	//heap.Print_heap_formated_likeInBook_for_small_heaps();
    std::cout <<"\n\n\n\n" << heap << std::endl << std::endl << std::endl << std::endl;
    heap.Print_heap_formated2();

    return 0;
    }
    */
    
    DaryMinHeap heap(2);
	int steps = 0;
    
    bool end = false;
    while (!end) {
        cout << endl << endl <<
            "\x1b[32m"
            "-----------------------------------------------------------------\n"
            "1. Napravi novi d-heap\n"
			"2. Dodaj jedan element\n"
            "3. Dodaj niz elemenata\n"
            "4. Dodaj niz random elemenata u opsegu\n"
            "5. Dodaj elemente iz datoteke (naziv datoteke: 'datoteka')\n"
			"6. Ispisi elemente kao niz\n"
            "7. Ispisi elemente kao formatirani heap\n"
            "8. Obrisi minimalni element\n"
            "9. Obrisi element sa zadate pozicije (u nizu)\n"
            "10. Obrisi element sa zadatim kljucem\n"
			"11. Konvertuj u novi d-heap novog reda\n"
			"12. Spoji dva heapa\n"
            "13. Ispitaj da li postoje elementi u heap-u\n"
            "14. Dohvati prvi element iz heap-a\n"
            "15. Tabela za performanse (nazivi datoteka: 'test_100'...test_100000)\n"
            "16. Ispisi elemente kao formatiran heap (samo za male visine)\n"
			"17. Obrisi heap\n"
            "0. Zavrsetak rada\n"
            "Vas izbor?\n\n"
            "\x1b[92m";

        int choice;
        cin >> choice;
        switch (choice) {

        case 1: { // Napravi novi d-heap
			heap.Delete_heap();
			cout << "Unesite d-arnost heap-a: ";
			int d;
			cin >> d;
            if (d <= 1) {
                cout << endl << "D-arnost heap-a mora biti veca od 1!" << endl;
                break;
            }
			heap = DaryMinHeap(d);
        } break;

        case 2: { // Dodaj element u d-heap
            if (Check_if_heap_exists(heap) == false) break; // Provera
			cout << "Unesite element koji zelite da dodate: ";
			int element;
			cin >> element;
			heap.Add(element, steps);
        } break;

        case 3: { // Dodaj niz elemenata
            if (Check_if_heap_exists(heap) == false) break; // Provera
			cout << "Unesite velicinu niza koji zelite da unesete: ";
            int n;
            cin >> n;
			cout << "Unesite niz elemenata koji zelite da dodate: ";
            int element;
            for (int i = 0; i < n; i++) {
				cin >> element;
				heap.Add(element, steps);
            }            
        } break;

        case 4: { // Dodaj niz random elemenata u opsegu
            if (Check_if_heap_exists(heap) == false) break; // Provera
            srand(time(0));
            cout << "Unesite velicinu niza koji zelite da unesete: ";
            int n, a, b, key;
            cin >> n;
            cout << "Unesite gornju i donju granicu niza: ";
            cin >> a >> b;
            for (int i = 0; i < n; i++) {
                key = (a + (rand() % (b - a + 1)));
				heap.Add(key, steps);
            }
        } break;
              
        case 5: { // Dodaj elemente iz datoteke (naziv datoteke: 'datoteka')
            if (Check_if_heap_exists(heap) == false) break; // Provera
            string datoteka = "datoteka.txt";
            heap.Add_from_txt(datoteka, steps);
        } break;
         
		case 6: { // Ispisi elemente kao niz
            if (Check_if_heap_exists(heap) == false) break; // Provera
			heap.Print_heap_as_array();
        } break;

        case 7: { // Ispisi elemente kao formatirani heap
            if (Check_if_heap_exists(heap) == false) break; // Provera
            cout << endl << heap << endl;
        } break;
            
		case 8: { // Obrisi minimalni element
            if (Check_if_heap_exists(heap) == false) break; // Provera
			heap.Delete_min(steps);
		} break;

        case 9: { // Obrisi element sa zadate pozicije (u nizu)
            if (Check_if_heap_exists(heap) == false) break; // Provera
			cout << "Unesite poziciju elementa koji zelite da obrisete: ";
            int index;
            cin >> index;
			heap.Delete_key_from_index(index, steps);
        } break;

        case 10: { // Obrisi element sa zadatim kljucem
            if (Check_if_heap_exists(heap) == false) break; // Provera
            cout << "Unesite kljuc koji zelite da obrisete: ";
            int key;
            cin >> key;
            heap.Delete_key_by_value(key, steps);
        } break;

        case 11: { // Konvertuj u novi d-heap novog reda
            if (Check_if_heap_exists(heap) == false) break; // Provera
            cout << "Unesite d-arnost u koju heap prelazi: ";
            int D;
            cin >> D;
            heap.Conver_into_new_dary(D, steps);
        } break;

        case 12: { // Spoji dva d-heapa
            if (Check_if_heap_exists(heap) == false) break; // Provera
			// Napravi drugi heap
			cout << "Unesite d-arnost drugog heap-a: ";
			int D;
			cin >> D;
			DaryMinHeap heap_pom(D);
            
            bool end12 = false;
            while (!end12) {
                // Dodaj elemente u drugi heap
                cout << endl << endl <<
                    "1. Dodaj element u drugi heap\n"
                    "2. Dodaj niz elemenata u drugi heap\n"
                    "3. Dodaj niz random elemenata u opsegu\n"
                    "4. Dodaj elemente iz datoteke u drugi heap (naziv datoteke: 'datoteka2')\n"
                    "5. Ispisi elemente drugog heap-a kao niz\n"
                    "6. Ispisi elemente drugog heap-a kao formatirani heap\n"
                    "0. SPOJI HEAP-ove\n"
                    "Vas izbor?\n\n";

                int choice12;
                cin >> choice12;
                switch (choice12) {

                case 1: { // Dodaj element u drugi heap
                    cout << "Unesite element koji zelite da dodate: ";
                    int element;
                    cin >> element;
                    heap_pom.Add(element, steps);
                } break;

                case 2: { // Dodaj niz elemenata u drugi heap
                    cout << "Unesite velicinu niza koji zelite da unesete: ";
                    int n;
                    cin >> n;
                    cout << "Unesite niz elemenata koji zelite da dodate: ";
                    int element;
                    for (int i = 0; i < n; i++) {
                        cin >> element;
                        heap_pom.Add(element, steps);
                    }
                } break;
                    
                case 3: { // Dodaj niz random elemenata u opsegu
                    srand(time(0));
                    cout << "Unesite velicinu niza koji zelite da unesete: ";
                    int n, a, b, key;
                    cin >> n;
                    cout << "Unesite gornju i donju granicu niza: ";
                    cin >> a >> b;
                    for (int i = 0; i < n; i++) {
                        key = (a + (rand() % (b - a + 1)));
                        heap_pom.Add(key, steps);
                    }
                } break;

                case 4: { // Dodaj elemente iz datoteke u drugi heap (naziv datoteke: 'datoteka2')
                    string datoteka = "datoteka2.txt";
                    heap_pom.Add_from_txt(datoteka, steps);
                } break;

                case 5: { // Ispisi elemente drugog heap-a kao niz
                    heap_pom.Print_heap_as_array();
                    cout << "\x1b[32m";
                } break;

                case 6: { // Ispisi elemente drugog heap-a kao formatirani heap
                    cout << endl << heap_pom << endl;
                    cout << "\x1b[32m";
                } break;

                case 0: { // SPOJI HEAP-ove
					cout << "Heapovi su spojeni!" << endl;
                    end12 = true;
                } break;
                    
                default: { // Default
                    cout << "Greska! Izaberite neku od ponudjenih opcija\n";
                } break;
                }
            }
			heap.Merge_heaps(heap_pom, steps);
            heap_pom.Delete_heap();
        } break;

        case 13: { // Ispitaj da li postoje elementi u heap-u
            if (Check_if_heap_exists(heap) == false) break; // Provera
			if (heap.Get_size() == 0) cout << "Heap je prazan" << endl;
			else cout << "Heap nije prazan, i ima " << heap.Get_size() << " elemenata" << endl;
        } break;

		case 14: { // Dohvati prvi element iz heap-a
			if (Check_if_heap_exists(heap) == false) break; // Provera
			cout << "Prvi element u heap-u je: " << heap.Get_min() << endl;
        } break;

		case 15: { // Tabela za performanse
			int Velicina[12] = { 0 };
			int Red[12] = { 0 };
			double time_add[12] = { 0 };  // Vreme za dodavanje
            int steps_add[12] = { 0 };   // Koraci za dodavanje
			double time_del[12] = { 0 };  // Vreme za brisanje
			int steps_del[12] = { 0 };   // Koraci za brisanje
            
            int D, num = 10;
            string file;
			auto start = high_resolution_clock::now(); // Inicijalizacija pocetka merenja vremena
            auto end = high_resolution_clock::now(); // Inicijalizacija kraja merenja vremena
			duration<double, std::micro> time_ellapsed_ms; // Inicijalizacija promenljive za vreme
            
            // Prolazenje kroz sve datoteke i merenje vremena i koraka
            for (int i = 0; i < 12; i++) {
                
                // D-arnost heap-a, ime za datoteku
                if (i % 3 == 0) { D = 2; num *= 10; }
                else if (i % 3 == 1) { D = 4; }
                else if (i % 3 == 2) { D = 8; }
                
                // Cuvanje Velicina i red
				Velicina[i] = num;
				Red[i] = D;

                DaryMinHeap heap_pom(D);
                file = "test_" + to_string(num) + ".txt";
                
                steps = 0;
                // Za add-ovanje racunanje vremena i broja koraka
                start = high_resolution_clock::now();
                heap_pom.Add_from_txt(file, steps);
                end = high_resolution_clock::now();
                time_ellapsed_ms = end - start;
				time_add[i] = time_ellapsed_ms.count();
				steps_add[i] = steps;
                
                steps = 0;
				// Za Delete-ovanje racunanje vremena i broja koraka
                start = high_resolution_clock::now();
                while (!heap_pom.Is_empty()) {
                    heap_pom.Delete_min(steps);
                }
                end = high_resolution_clock::now();
                time_ellapsed_ms = end - start;
				time_del[i] = time_ellapsed_ms.count();
				steps_del[i] = steps;

                heap_pom.Delete_heap();
            }           

            // Ispis
			cout << endl << "\x1b[37mVreme se meri u mikrosekundama";
            // Zaglavlje tabele ispis
            cout << endl << endl;
            cout << setw(3) << "\x1b[37mbr" << "|";
            cout << setw(26) << "\x1b[35mVelicina i red" << "|";
            cout << setw(22) << "\x1b[94mVreme umetanja" << "|";
            cout << setw(29) << "\x1b[91mBroj koraka umetanja" << "|";
            cout << setw(22) << "\x1b[94mVreme brisanja" << "|";
            cout << setw(28) << "\x1b[91mBroj koraka brisanja" << endl;
            cout << "\x1b[37m-----------------------------------------------------------------------------------------------------------------------" << endl;

            // Kolone ispis
            for (int i = 0; i < 12; i++) {
                cout << setw(2) << "\x1b[37m" << i;
                cout << setw(20) << "\x1b[35m" << Velicina[i] << "," << Red[i];
                cout << setw(16) << "\x1b[94m" << time_add[i];
                cout << setw(22) << "\x1b[91m" << steps_add[i];
                cout << setw(16) << "\x1b[94m" << time_del[i];
                cout << setw(22) << "\x1b[91m" << steps_del[i] << endl;
            }
            cout << endl;
        } break;

        case 16: { // Ispisi elemente kao formatiran heap (samo za male visine)
            if (Check_if_heap_exists(heap) == false) break; // Provera
            heap.Print_heap_formated_likeInBook_for_small_heaps();
        } break;

        case 17: { // Obrisi heap
            heap.Delete_heap();
        } break;

        case 0: { // Zavrsetak rada
            heap.Delete_heap();
            end = true;
        } break;

		default: { // Default
            cout << "Greska! Izaberite neku od ponudjenih opcija\n";
        } break;
        }
    }
    return 0;
}

// Nazivi datoteka:     datoteka, datoteka2,        test_100, test_1000, test_10000, test_100000