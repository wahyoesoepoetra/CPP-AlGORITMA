#include <iostream>
using namespace std;

int main() {
    int n;

    cout << "Masukkan jumlah data: ";
    cin >> n;

	if (cin.fail()) {
	    cout << "Input invalid, Masukkan angka." << endl;
	    return 0;
	}
	
	if (n <= 0) {
	    cout << "Nomor invalid, Jumlah data harus lebih dari 0." << endl;
	    return 0;
	}

    int data[n];

    for (int i = 0; i < n; i++)
     {
        cout << "Masukkan data ke-" << i + 1 << ": ";
        cin >> data[i];

        if (cin.fail()) 
        {
            cout << "Input invalid, Masukkan angka yang benar." << endl;
            return 0;
        }
    }

    cout << "\nData sebelum diurutkan: ";
    for (int i = 0; i < n; i++) {
        cout << data[i] << " ";
    }

    bool Terurut = true;

    for (int i = 1; i < n; i++)
    {       
        if (data[i] < data[i - 1]) 
        {
            Terurut = false;
            break;
        }
    }

    if (Terurut) 
    {
        cout << "\nNomor sudah terurut" << endl;
        return 0;
    } 
    else 
    {
        cout << "\nNomor belum terurut" << endl;
    }

    for (int i = 1; i < n; i++)
    {
        int key = data[i];
        int j = i - 1;

        while (j >= 0 && data[j] > key) {
            data[j + 1] = data[j];
            j--;

        }

        data[j + 1] = key;
    }

    cout << "\nData setelah diurutkan: ";
    for (int i = 0; i < n; i++) {
        cout << data[i] << " ";
    }

    cout << "\nPengurutan selesai" << endl;

    return 0;
}