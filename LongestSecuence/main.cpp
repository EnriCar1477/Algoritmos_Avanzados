#include <iostream>
#include <vector>
using namespace std;
#define N 8

int calcularLongitud(int value[N],int indice) {
    int longitud=1;
    if (indice==7) {
        cout<<" ";
    }
    int valorActual=value[indice];
    for (int i = indice; i >= 0; i--) {
            if (value[i] < valorActual) {
                longitud++;
                valorActual = value[i];
            }
    }
    return longitud;
}
int main() {
    int value[]{-7, 10, 9, 2, 3, 8, 8, 1};
    int subsecLength[N];
    for (int i = 0; i < N; i++) {
        subsecLength[i] = 1;
    }
    for (int i = 1; i < N; i++) {
        for (int j=0; j<i; j++) {
            if (value[i] > value[j]) {
                subsecLength[i] = max(subsecLength[j]+1,subsecLength[i]);
            }
        }
    }
    for (int i = 0; i < N; i++) {
        cout << subsecLength[i] << " ";
    }

    return 0;
}