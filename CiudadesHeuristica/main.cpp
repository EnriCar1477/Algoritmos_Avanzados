#include <algorithm>
#include <iostream>
#include <vector>
#define  N 8
using namespace std;
struct Nodo {
    int punto;
    int distancia;
};

bool comparar(Nodo a,Nodo b) {
    return a.distancia < b.distancia;
}
int minimaruta(int inicio,int fin,int mapa[][N]) {
    int ciudad=inicio;
    int total=0;
    vector<Nodo> vecinos;
    while (ciudad!=fin) {
        for (int i = 0; i < N; i++) {
            if (mapa[ciudad][i] > 0) {
                vecinos.push_back({i,mapa[ciudad][i]});
            }
        }
        if (vecinos.empty()) {
             cout<<"No hay solución" << endl;
            return 0;

        }
        sort(vecinos.begin(), vecinos.end(),comparar);
        ciudad=vecinos[0].punto;
        total+=vecinos[0].distancia;
        vecinos.clear();
    }
    return total;
}
int main() {
    int mapa[][N]={
        {0,4,5,6,0,0,0,0},
        {0,0,0,0,2,0,0,0},
        {0,0,0,0,0,0,0,3},
        {0,0,0,0,0,3,0,0},
        {0,0,0,0,0,0,10,0},
        {0,0,0,0,0,0,2,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0}
    };
    int respuesta=minimaruta(0,6,mapa);
    cout<<respuesta<<endl;
    return 0;
}