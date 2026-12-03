#include <iostream>
#include <vector>
using namespace  std;

bool verificación(int k,vector<int >soluciones) {
    for(int i=0; i<soluciones.size(); i++) {
        for(int j=i; j<soluciones.size(); j++) {
            if (abs(soluciones[i]-soluciones[j])==k) return true;
        }
    }
    return false;
}
void resolverProblem(int *t,int p,int k,int &contador,int indice,vector<int >soluciones) {
    if (p==0 and verificación(k,soluciones)){
        contador++;
        return;
    }
    int pesoActual=p;
    if (t[indice]<=pesoActual) {
        soluciones.push_back(pesoActual);
        resolverProblem(t,pesoActual-t[indice],k,contador,(indice+1),soluciones);
    }else {
        soluciones.erase(soluciones.begin()+soluciones.size()-1);
        resolverProblem(t,pesoActual,k,contador,indice-1,soluciones);
    }
}
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    int p=15;
    int t[6]={2,8,9,6,7,6};
    int k=4;
    int contador=0;
    int indice;
    vector<int> soluciones;
    resolverProblem(t,p,k,contador,indice,soluciones);
    cout<<contador<<endl;
    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}