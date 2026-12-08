#include <iostream>
#include <string>
using namespace std;

struct infoKelipatan {
    string nama;
    int nilai;
};

infoKelipatan kelipatan[5] = {
    {"", 0},
    {"Biner", 2},
    {"Oktal", 8},
    {"Desimal", 10},
    {"Heksadesimal", 16}
};

struct Bilangan {
    char simbol;
    int nilai;
};

Bilangan desimal[10] = {
    {'0', 0}, {'1', 1}, {'2', 2}, {'3', 3}, {'4', 4},
    {'5', 5}, {'6', 6}, {'7', 7}, {'8', 8}, {'9', 9}
};

Bilangan hexal[12] = {
    {'A', 10}, {'B', 11}, {'C', 12}, {'D', 13}, {'E', 14}, {'F', 15},
    {'a', 10}, {'b', 11}, {'c', 12}, {'d', 13}, {'e', 14}, {'f', 15}
};

int pilAsal, pilTujuan, pilError, pilUlang;
string inputBil;
long long nilaiDesimal;
string hasilAkhir;

bool balikMenuUtama;
bool ulangProgram;
bool angkaValid;

int cariNilai(char c) {
    for (int i = 0; i < 10; i++) {
        if (desimal[i].simbol == c) {
            return desimal[i].nilai;
        }
    }
    for (int i = 0; i < 12; i++) {
        if (hexal[i].simbol == c) {
            return hexal[i].nilai;
        }
    }
    return -1; 
}

bool cekValid(string inputBil, int pilAsal) {
    if (inputBil == "") return false;
    
    for (int i = 0; i < inputBil.length(); i++) {
        char c = inputBil[i];
        int nilai = cariNilai(c);

        if (nilai == -1) return false;                
        if (pilAsal == 1 && nilai > 1) return false;  
        if (pilAsal == 2 && nilai > 7) return false;  
        if (pilAsal == 3 && nilai > 9) return false;  
        if (pilAsal == 4 && nilai > 15) return false; 
    }
    return true;
}

long long keDesimal(string inputBil, int kelipatan) {
    long long hasil = 0;
    long long pengali = 1;
    
    for (int i = inputBil.length() - 1; i >= 0; i--) {
        char c = inputBil[i];
        int nilai = cariNilai(c);

        hasil = hasil + (nilai * pengali);
        pengali = pengali * kelipatan;
    }
    return hasil;
}

string dariDesimal(long long hasilDec, int kelipatan) {
    if (hasilDec == 0) {
        return "0";
    }
    
    string hasil = "";
    
    while (hasilDec > 0) {
        int sisa = hasilDec % kelipatan;
        
        if (sisa < 10) {
            hasil = desimal[sisa].simbol + hasil;     
        } else {
            hasil = hexal[sisa - 10].simbol + hasil;   
        }
        
        hasilDec = hasilDec / kelipatan;
    }
    return hasil;
}

int main() {
    do {
        ulangProgram = false;
        do {
            balikMenuUtama = false;
            do {
                cout << "\n=== PILIH BILANGAN AWAL ===\n";
                cout << "1. Biner\n";
                cout << "2. Oktal\n";
                cout << "3. Desimal\n";
                cout << "4. Heksadesimal\n";
                cout << "0. Keluar\n";
                cout << "Pilihan (0-4): ";
                cin >> pilAsal;

                if (pilAsal == 0) {
                    cout << "Program selesai.\n";
                    return 0; 
                } else if (pilAsal < 1 || pilAsal > 4) {
                    cout << "[!] Error: Pilihan diluar daftar menu!\n";
                }
            } while (pilAsal < 1 || pilAsal > 4);

            angkaValid = false;
            do {
                cout << "\nMasukkan bilangan " << kelipatan[pilAsal].nama << ": ";
                cin >> inputBil;

                if (cekValid(inputBil, pilAsal)) {
                    angkaValid = true; 
                } else {
                    cout << "Error: Angka tidak sesuai dengan format " << kelipatan[pilAsal].nama << "!\n";
                    cout << "1. Ketik ulang bilangan\n";
                    cout << "2. Balik ke menu awal\n";
                    cout << "Pilihan (1-2): ";
                    cin >> pilError;

                    if (pilError == 2) {
                        balikMenuUtama = true; 
                        break; 
                    }
                }
            } while (angkaValid == false);

        } while (balikMenuUtama == true);

        do {
            cout << "\n=== KONVERSI " << kelipatan[pilAsal].nama << " (" << inputBil << ") KE ===\n";
            cout << "1. Biner\n";
            cout << "2. Oktal\n";
            cout << "3. Desimal\n";
            cout << "4. Heksadesimal\n";
            cout << "Pilihan (1-4): ";
            cin >> pilTujuan;

            if (pilTujuan < 1 || pilTujuan > 4) {
                cout << "[!] Error: Pilihan tujuan diluar daftar menu!\n";
            }
        } while (pilTujuan < 1 || pilTujuan > 4);

        nilaiDesimal = keDesimal(inputBil, kelipatan[pilAsal].nilai);
        hasilAkhir = dariDesimal(nilaiDesimal, kelipatan[pilTujuan].nilai);

        cout << "\n>>> HASIL KONVERSI <<<\n";
        cout << kelipatan[pilAsal].nama << " (" << inputBil << ") -> " 
             << kelipatan[pilTujuan].nama << " (" << hasilAkhir << ")\n";

        cout << "\nApakah ingin melakukan konversi lagi?\n";
        cout << "1. Ya, ulangi dari awal\n";
        cout << "0. Tidak, keluar program\n";
        cout << "Pilihan: ";
        cin >> pilUlang;

        if (pilUlang == 1) {
            ulangProgram = true;
        }

    } while (ulangProgram == true);

    cout << "Program selesai.\n";
    return 0;
}
