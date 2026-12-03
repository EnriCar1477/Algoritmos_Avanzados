#include <iostream>
#include <vector>
using namespace std;
int main() {
    /*int valores[4]{2,5,10,12};
    vector<int> sumas[4];
    sumas[0].push_back(valores[0]);
    for (int i = 1; i < 4; i++) {
        sumas[i].push_back(valores[i]);
        for (int j = 0; j < i; j++) {
            for (int k = 0; k < sumas[j].size(); k++) {
                sumas[i].push_back(valores[i]+sumas[j][k]);
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < sumas[i].size(); j++) {
            cout << sumas[i][j] << " ";
        }
        cout << endl;
    }*/
    int valores[] = {2,5,10};
    int N = 3;

    // suma máxima posible
    int maxSuma = 2 + 5 + 10;

    bool dp[18] = {false};

    // CASO BASE
    dp[0] = true;

    // PROGRAMACIÓN DINÁMICA
    for(int i = 0; i < N; i++) {

        int moneda = valores[i];

        // recorrer hacia atrás (0/1)
        for(int s = maxSuma; s >= moneda; s--) {

            if(dp[s - moneda])
                dp[s] = true;
        }
    }

    // Mostrar montos alcanzables
    for(int s = 1; s <= maxSuma; s++) {
        if(dp[s])
            cout << s << " ";
    }
    return 0;
}