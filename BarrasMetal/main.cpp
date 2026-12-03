#include <algorithm>
#include <iostream>
#include <vector>
#define N 5
using namespace std;
struct Pedido {
    int numero;
    int dimensiones;
    int cantidad;
    int ganancia;
};
bool comparar(Pedido ped1, Pedido ped2) {
    return (double)ped1.ganancia/ped1.dimensiones > (double)ped2.ganancia/ped2.dimensiones;
}
int AtenderPedidos(vector<Pedido> pedidos,int barras[],int cantidad) {
    sort(pedidos.begin(),pedidos.end(),comparar);
    int ganancia = 0;
    int contadorBarras = 0;
    for (int i=0;i<cantidad;i++) {
        while (contadorBarras< 20) {
            if (barras[contadorBarras] >= pedidos[i].dimensiones) {
                barras[contadorBarras] -= pedidos[i].dimensiones;
                pedidos[i].cantidad--;
            }else {
                contadorBarras++;
            }
            if (pedidos[i].cantidad == 0) {
                ganancia+=pedidos[i].ganancia;
                break;
            }
        }

    }
    return ganancia;
}
int main() {
    int barras[20]{};
    for (int i = 0; i < 20; i++) {
        barras[i]=10;
    }
    vector<Pedido> pedidos {
        {1,10,5,10},
        {2,20,10,20},
        {3,1,18,15},
        {4,3,1,5},
        {5,1,1,2}
    };
    int ganancias=AtenderPedidos(pedidos,barras,N-1);
    cout<<ganancias<<endl;
    for (int i = 0; i < 20; i++) {
        cout<<barras[i]<<" ";
    }
    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}
/*int AtenderPedidos(vector<Pedido> pedidos){

    sort(pedidos.begin(), pedidos.end(), comparar);

    vector<int> barras;
    int gananciaTotal = 0;

    for(auto &p : pedidos){

        while(p.cantidad > 0){

            bool colocado = false;

            // intentar colocar en barras existentes
            for(int i=0;i<barras.size();i++){
                if(barras[i] >= p.dimensiones){
                    barras[i] -= p.dimensiones;
                    p.cantidad--;
                    colocado = true;
                    break;
                }
            }

            // crear nueva barra
            if(!colocado){
                barras.push_back(10 - p.dimensiones);
                p.cantidad--;
            }
        }

        gananciaTotal += p.ganancia;
    }

    return gananciaTotal;
}

int main(){

    vector<Pedido> pedidos{
            {1,10,5,10},
            {2,20,10,20},
            {3,1,18,15},
            {4,3,1,5},
            {5,1,1,2}
    };

    cout<<"Ganancia total: "
        <<AtenderPedidos(pedidos)<<endl;
}*/