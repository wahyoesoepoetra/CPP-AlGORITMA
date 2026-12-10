#include <cctype>
#include <cstddef>
#include <iostream>
#include <string>
using namespace std;

class AntreanCuciMotor
{
private:
    struct Node 
    {
        string nomorPlat;
        Node* next; 

        Node(const string& plat) 
        {
            nomorPlat = plat;
            next = NULL;
        }
    };

    Node* front;
    Node* rear;
    int jumlah;

   
    AntreanCuciMotor(const AntreanCuciMotor&);
    AntreanCuciMotor& operator=(const AntreanCuciMotor&);

   
    static string normalisasi(const string& teks)
    {
        size_t awal = teks.find_first_not_of(" \t");
        if (awal == string::npos)
        {
            return "";
        }

        size_t akhir = teks.find_last_not_of(" \t");

        string hasil = teks.substr(awal, akhir - awal + 1);

        for (size_t i = 0; i < hasil.size(); i++)
        {
            hasil[i] = static_cast<char>(
                toupper(static_cast<unsigned char>(hasil[i]))
            );
        }

        return hasil;
    }

    bool sudahAda(const string& plat) const
    {
        for (Node* sekarang = front;
             sekarang != NULL;
             sekarang = sekarang->next)
        {
            if (sekarang->nomorPlat == plat)
            {
                return true;
            }
        }

        return false;
    }

public:
    AntreanCuciMotor() : front(NULL), rear(NULL), jumlah(0) {}

    void tambahMotor()
    {
        string input;

        cout << "Masukkan nomor plat motor: ";
        if (!getline(cin, input))
        {
            cout << "\nInput berakhir.\n";
            return;
        }

        string plat = normalisasi(input);

        if (plat.empty())
        {
            cout << "Nomor plat tidak boleh kosong.\n";
            return;
        }

        if (sudahAda(plat))
        {
            cout << "Motor " << plat << " sudah ada di antrean.\n";
            return;
        }

        Node* motorBaru = new Node(plat);

        if (front == NULL)
        {
            front = motorBaru;
            rear = motorBaru;
        }
        else
        {
            rear->next = motorBaru;
            rear = motorBaru;
        }

        jumlah++;

        cout << "Motor " << plat << " masuk ke antrean. "
             << "(Jumlah menunggu: " << jumlah << ")\n";
    }

    void cuciMotorBerikutnya()
    {
        if (front == NULL)
        {
            cout << "Antrean kosong. Belum ada motor untuk dicuci.\n";
            return;
        }

        Node* motorDicuci = front;

        cout << "Motor " << motorDicuci->nomorPlat
             << " mendapat giliran untuk dicuci.\n";

        front = front->next;
        delete motorDicuci;
        jumlah--;

        if (front == NULL)
        {
            rear = NULL;
        }
    }

    void tampilkanAntrean() const
    {
        if (front == NULL)
        {
            cout << "Antrean kosong.\n";
            return;
        }

        cout << "Urutan motor yang menunggu (" << jumlah << "): ";

        Node* sekarang = front;

        while (sekarang != NULL)
        {
            cout << sekarang->nomorPlat;

            if (sekarang->next != NULL)
            {
                cout << " -> ";
            }

            sekarang = sekarang->next;
        }

        cout << '\n';
    }

    ~AntreanCuciMotor()
    {
        while (front != NULL)
        {
            Node* motorDihapus = front;
            front = front->next;
            delete motorDihapus;
        }
    }
};

int main()
{
    AntreanCuciMotor antrean;
    string pilihan;

    while (true)
    {
        cout << "\n=== ANTREAN CUCI MOTOR ===\n";
        cout << "1. Tambah motor ke antrean\n";
        cout << "2. Cuci motor berikutnya\n";
        cout << "3. Tampilkan antrean\n";
        cout << "4. Keluar\n";
        cout << "Pilih menu: ";

        // Berhenti jika input habis (EOF), supaya tidak looping selamanya.
        if (!getline(cin, pilihan))
        {
            cout << "\nInput berakhir. Program selesai.\n";
            break;
        }

        if (pilihan == "1")
        {
            antrean.tambahMotor();
        }
        else if (pilihan == "2")
        {
            antrean.cuciMotorBerikutnya();
        }
        else if (pilihan == "3")
        {
            antrean.tampilkanAntrean();
        }
        else if (pilihan == "4")
        {
            cout << "Program selesai.\n";
            break;
        }
        else
        {
            cout << "Pilihan tidak valid. Pilih menu 1 sampai 4.\n";
        }
    }

    return 0;
}