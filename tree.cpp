#include <iostream>
#include <climits>
using namespace std;



int main() {
    const int MAX = 100;
    int graf[MAX][MAX];
    int parent[MAX], key[MAX];
    bool dikunjungi[MAX];
    int n;

    cout << "Masukkan jumlah simpul: ";
    cin >> n;

    if (cin.fail() || n <= 0 || n > MAX)
    {
        cout << "Jumlah simpul tidak valid!" << endl;
        return 0;
    }

    cout << "Masukkan matriks ketetanggaan:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
        {
            cin >> graf[i][j];

            if (cin.fail() || graf[i][j] < 0)
            {
                cout << "Bobot tidak valid!" << endl;
                return 0;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        if (graf[i][i] != 0) {
            cout << "Diagonal harus 0!" << endl;
            return 0;
        }

        for (int j = i + 1; j < n; j++) {
            if (graf[i][j] != graf[j][i]) {
                cout << "Matriks harus simetris!" << endl;
                return 0;
            }
        }
        key[i] = INT_MAX;
        parent[i] = -1;
        dikunjungi[i] = false;
    }

    key[0] = 0;
    int total = 0;

    cout << "\nHasil Minimum Spanning Tree:\n";

    for (int i = 0; i < n; i++)
    {
        int u = -1;

        for (int j = 0; j < n; j++)
        {
            if (!dikunjungi[j] &&
                (u == -1 || key[j] < key[u]))
            {
                u = j;
            }
        }

        if (u == -1 || key[u] == INT_MAX)
        {
            cout << "Graf tidak terhubung!" << endl;
            return 0;
        }

        dikunjungi[u] = true;

        if (parent[u] != -1)
        {
            cout << parent[u] + 1 << " - "
                 << u + 1 << " : "
                 << key[u] << endl;

            total += key[u];
        }

        for (int v = 0; v < n; v++)
        {
            if (graf[u][v] > 0 &&
                !dikunjungi[v] &&
                graf[u][v] < key[v])
            {
                key[v] = graf[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\nTotal bobot minimum: "
         << total << endl;

    return 0;
}