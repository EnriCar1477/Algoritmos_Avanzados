#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
struct objeto {
    int id;
    int peso;
};
struct Solucion {
    int idPaquete;
    int idCamion;
};
bool compararPaq(objeto a,objeto b) {
    return a.peso > b.peso;
}
bool compararCams(objeto a,objeto b) {
    return a.peso < b.peso;
}
void cargarCamion(objeto *paquetes,objeto *camiones,int n,int m) {
    vector<Solucion> solucion;
    vector<objeto> paqs;
    vector<objeto> cams;
    int cont=0;
    paqs.insert(paqs.begin(),paquetes,paquetes+n);
    cams.insert(cams.begin(),camiones,camiones+m);
    sort(paqs.begin(),paqs.end(),compararPaq);
    while (not paqs.empty()) {
        sort(cams.begin(),cams.end(),compararCams);
        for (int i=0;i<cams.size();i++) {
            if (cams[i].peso >= paqs[0].peso) {
                solucion.push_back({paqs[0].id,cams[i].id});
                cams[i].peso = cams[i].peso-paqs[0].peso ;
                break;
            }
        }
        paqs.erase(paqs.begin());
    }
    for (int i=0;i<solucion.size();i++) {
        cout << solucion[i].idPaquete <<"  "<<solucion[i].idCamion<< endl;
    }

}// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    objeto paquetes[6]={{1,150},{2,100},{3,180},{4,50},{5,120},{6,10}};
    objeto camiones[5]={{1,250},{2,200},{3,200},{4,100},{5,300}};
    int N=sizeof(paquetes)/sizeof(paquetes[0]);
    int m=sizeof(camiones)/sizeof(camiones[0]);
    cargarCamion(paquetes,camiones,N,m);
    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}