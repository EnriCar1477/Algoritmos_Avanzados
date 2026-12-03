#include <iostream>
using namespace std;

int main() {

    int n;
    cin >> n;

    long long dp[46][3] = {0};
    dp[1][0] = 1; // Blanco
    dp[1][1] = 1; // Rojo
    dp[1][2] = 0;
    dp[2][0] = 1; // Blanco
    dp[2][1] = 1; // Rojo
    dp[2][2] = 2;
    // Azul imposible
    for(int i = 3; i <= n; i++) {

        // termina en blanco
        dp[i][0] = dp[i-1][1] + dp[i-2][1];

        // termina en rojo
        dp[i][1] = dp[i-1][0] + dp[i-2][0];
    }

    long long respuesta = dp[n][0] + dp[n][1];

    cout << respuesta << endl;

    return 0;
}