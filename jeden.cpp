#include <iostream>
#include <string>
using namespace std;

void dodaj_osobe(string *tabImie, string * tabNazwisko, int *tabIndeks, string imie, string nazwisko, int indeks, int i){
    tabImie[i]= imie;
    tabNazwisko[i] = nazwisko;
    tabIndeks[i] = indeks;
}

bool lista_obecnosci(string * tabNazwisko, bool * tabObecnosc, string nazwisko, int n){
    for(int i=0; i<n; i++){
        if(tabNazwisko[i]==nazwisko){
            tabObecnosc[i] = true;
            return true;
        }
    }
    return false;
}

void usuwanie(string *tabImie, string *tabNazwisko, int *tabIndeks, bool *tabObecnosc, int &n, string usuwany){
    for(int i=0; i<n; i++){
        if(tabNazwisko[i]==usuwany){
            for(int j=i; j<n-1; j++){
                tabImie[j]=tabImie[j+1];
                tabNazwisko[j]=tabNazwisko[j+1];
                tabIndeks[j]=tabIndeks[j+1];
                tabObecnosc[j]=tabObecnosc[j+1];
               
            }
            n--;
            cout << "Usunieto osobe o nazwisku " << usuwany << "\n";
            return;
        }
    }
    cout << "Nie znaleziomo osoby \n";
}

bool edytowanie(string *tabImie, string *tabNazwisko, int *tabIndeks, bool *tabObecnosc, int n, string edytowany, int wybor, string noweImie, string noweNazwisko, int nowyIndeks, bool nowaObecnosc){
    for(int i=0; i<n; i++){
        if(tabNazwisko[i]==edytowany){
            switch(wybor){
                case 1:
                    tabImie[i]=noweImie;
                    break;
                case 2:
                    tabNazwisko[i]=noweNazwisko;
                    break;
                case 3:
                    tabIndeks[i]=nowyIndeks;
                    break;
                case 4:
                    tabObecnosc[i]=nowaObecnosc;
                    break;
                default:
                    return false;
            }
            return true;
        }
    }
    return false;
}

void drukowanie(string *tabNazwisko, string *tabImie, int *tabIndeks, bool *tabObecnosc, int i){
    cout << tabImie[i] << " " << tabNazwisko[i] << " " << tabIndeks[i] << " ";
    if(tabObecnosc[i]){
        cout << "1\n";
    }else{
        cout << "0\n";
    }
}

int main(){
    int n;
    cout << "Ile osob?\n";
    cin >> n;

    if(n==0){
        cout << "Brak osob na liscie";
        return 0;
    }

    string *tabNazwisko = new string[n];
    string *tabImie = new string[n];
    int *tabIndeks = new int[n];
    bool *tabObecnosc = new bool[n]();

    cout << "Dodaj " << n << " osob (imie, nazwisko, nr_indeksu)\n"; 
    for(int i=0; i<n; i++){
        string imie;
        string nazwisko;
        int indeks;
        cin >> imie >> nazwisko >> indeks;
        dodaj_osobe(tabImie, tabNazwisko, tabIndeks, imie, nazwisko, indeks, i);
    }

    cout << "Ustaw obecnosc\n";
    for(int i=0; i<n; i++){
        string nazwisko;
        cin >> nazwisko;

        if(!lista_obecnosci(tabNazwisko, tabObecnosc, nazwisko, n)){
            cout << "Nie znaleziono osoby\n";
        }
    }

    string pytanie1;
    cout << "Czy chcesz kogos usunac? (TAK/NIE)\n";
    cin >> pytanie1;
    if(pytanie1=="TAK"){
        cout << "Ile osob chcesz usunac?\n";
        int ile_usuwamy;
        cin >> ile_usuwamy;
        for(int i=0; i<ile_usuwamy; i++){
        cout << "Podaj nazwisko do usuniecia.\n";
        string usuwany;
        cin >> usuwany;
        usuwanie(tabImie, tabNazwisko, tabIndeks, tabObecnosc, n, usuwany);
        }
    }

    string pytanie2;
    cout << "Czy chcesz cos edytowac? (TAK/NIE)?\n";
    cin >> pytanie2;

    if(pytanie2=="TAK"){
        cout << "Ile rzeczy chcesz edytowac?\n";
        int ile_edycji;
        cin >> ile_edycji;

        for(int i=0; i<ile_edycji; i++){
            cout << "Podaj nazwisko do edycji\n";
            string edytowany;
            cin >> edytowany;

            cout << "Co chcesz edytowac?\n 1-imie 2-nazwisko 3-indeks 4-obecnosc\n";
            int wybor;
            cin >> wybor;

            string noweImie=" ";
            string noweNazwisko=" ";
            int nowyIndeks=0;
            bool nowaObecnosc=false;

            cout << "Wpisz nowe: ";

            switch(wybor){
                case 1:
                    cin >> noweImie;
                    break;
                case 2:
                    cin >> noweNazwisko;
                    break;
                case 3:
                    cin >> nowyIndeks;
                    break;
                case 4:
                    cin >> nowaObecnosc;
                    break;
                default:
                    cout << "Cos poszlo nie tak.\n";
            }
            edytowanie(tabImie, tabNazwisko, tabIndeks, tabObecnosc, n, edytowany, wybor, noweImie, noweNazwisko, nowyIndeks, nowaObecnosc);
        }
    }

    cout << "\n\n\n";

    cout << "Drukowanie listy\n";
    for(int i=0; i<n; i++){
        drukowanie(tabImie, tabNazwisko, tabIndeks, tabObecnosc,i);
    }
}