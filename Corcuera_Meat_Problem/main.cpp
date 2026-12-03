#include <iostream>
#include <cmath>
using namespace std;

/*
Estrategia:
Se emplea BACKTRACKING para generar subconjuntos
que sumen exactamente P. Cuando se encuentra un
pedido válido se reservan los cortes y se vuelve
a buscar otro pedido con los cortes restantes.
*/

bool cumpleK(int sol[], int n, int k){
    for(int i=0;i<n;i++)
        for(int j=i+1;j<n;j++)
            if(abs(sol[i]-sol[j])<=k)
                return true;
    return false;
}

bool backtracking(int t[], bool usado[], int n,
                  int P, int k,
                  int sol[], int nivel,
                  int suma, int inicio){

    if(suma==P){
        if(cumpleK(sol,nivel,k)){
            cout<<"{ ";
            for(int i=0;i<nivel;i++)
                cout<<sol[i]<<" ";
            cout<<"}"<<endl;

            return true;
        }
        return false;
    }

    if(suma>P) return false;

    for(int i=inicio;i<n;i++){
        if(!usado[i]){

            usado[i]=true;
            sol[nivel]=t[i];

            if(backtracking(t,usado,n,P,k,
                            sol,nivel+1,
                            suma+t[i],i+1))
                return true;

            usado[i]=false; // backtrack
        }
    }
    return false;
}

int main(){

    int t[]={2,8,9,6,7,6};
    int n=6;
    int P=15;
    int k=4;

    bool usado[100]={false};
    int sol[100];

    int pedidos=0;

    while(backtracking(t,usado,n,P,k,sol,0,0,0))
        pedidos++;

    if(pedidos==0)
        cout<<"No se puede atender el pedido"<<endl;
    else
        cout<<"Numero de pedidos: "<<pedidos<<endl;

    return 0;
}//NO BORRES TEMPLATE CONDICION DE SALIDA POSIBLES CAMINOS  SI-ES VALIDO
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
