#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

/*
============================================================
ESTRATEGIA: BACKTRACKING (tipo KNAPSACK)
============================================================

Para cada paciente se decide:

1) Lavar su ropa
2) No lavar su ropa

Se exploran todas las combinaciones posibles
y se guarda la mejor solución:

- mayor ocupación de lavadora
- menor costo total
============================================================
*/

struct Resultado{
    vector<int> lavada;
    vector<int> noLavada;
    int pesoUsado = 0;
    double costoTotal = 1e18;
};

//------------------------------------------------------------
// BACKTRACKING
//------------------------------------------------------------
void backtracking(int i,
                  vector<int>& ropa,
                  int Q,
                  double costoKg,
                  vector<int>& actualLavada,
                  vector<int>& actualNoLavada,
                  int pesoActual,
                  Resultado& mejor){

    //--------------------------------------------------------
    // CASO BASE
    //--------------------------------------------------------
    if(i == ropa.size()){

        double costoActual = pesoActual * costoKg;

        // maximizar ocupación
        if(pesoActual > mejor.pesoUsado ||
           (pesoActual == mejor.pesoUsado &&
            costoActual < mejor.costoTotal)){

            mejor.pesoUsado = pesoActual;
            mejor.costoTotal = costoActual;
            mejor.lavada = actualLavada;
            mejor.noLavada = actualNoLavada;
        }
        return;
    }

    //--------------------------------------------------------
    // OPCION 1: LAVAR
    //--------------------------------------------------------
    if(pesoActual + ropa[i] <= Q){

        actualLavada.push_back(ropa[i]);

        backtracking(i+1, ropa, Q, costoKg,
                     actualLavada,
                     actualNoLavada,
                     pesoActual + ropa[i],
                     mejor);

        // BACKTRACK
        actualLavada.pop_back();
    }

    //--------------------------------------------------------
    // OPCION 2: NO LAVAR
    //--------------------------------------------------------
    actualNoLavada.push_back(ropa[i]);

    backtracking(i+1, ropa, Q, costoKg,
                 actualLavada,
                 actualNoLavada,
                 pesoActual,
                 mejor);

    // BACKTRACK
    actualNoLavada.pop_back();
}


//------------------------------------------------------------
// PROCESAR UN PISO
//------------------------------------------------------------
Resultado procesarPiso(vector<int> ropa,
                       int Q,
                       double costoKg){

    Resultado mejor;

    vector<int> lavada;
    vector<int> noLavada;

    backtracking(0, ropa, Q, costoKg,
                 lavada, noLavada,
                 0, mejor);

    return mejor;
}


//------------------------------------------------------------
// MAIN
//------------------------------------------------------------
int main(){

    int Q = 50;

    // Datos del enunciado
    vector<vector<int>> pisos = {
        {14,11,10,19,14,11},
        {20,11,11,10,15,17,8},
        {15,16,15,16},
        {11,4,19,12,10},
        {18,12}
    };

    double costos[] = {5,6,8,5,9};

    double totalCapacidad = 0;
    double totalUsado = 0;

    int pisoMax=-1, pisoMin=-1;
    double maxUso=-1, minUso=1e18;

    int pisoMasFamilia=-1, pisoMenosFamilia=-1;
    int maxFamilia=-1, minFamilia=1e18;

    //--------------------------------------------------------
    // PROCESAR TODOS LOS PISOS
    //--------------------------------------------------------
    for(int i=0;i<pisos.size();i++){

        cout<<"\n===== Piso "<<i+1<<" =====\n";

        Resultado r = procesarPiso(pisos[i],Q,costos[i]);

        cout<<"Ropa lavada: ";
        for(int x:r.lavada) cout<<x<<" ";
        cout<<endl;

        cout<<"Ropa NO lavada: ";
        for(int x:r.noLavada) cout<<x<<" ";
        cout<<endl;

        cout<<"Peso usado: "<<r.pesoUsado<<" Kg"<<endl;
        cout<<"Costo: S/ "<<fixed<<setprecision(2)
            <<r.costoTotal<<endl;

        //----------------------------------------------------
        // Estadisticas
        //----------------------------------------------------
        double uso = (double)r.pesoUsado/Q*100;

        totalCapacidad += Q;
        totalUsado += r.pesoUsado;

        if(uso > maxUso){
            maxUso = uso;
            pisoMax = i+1;
        }

        if(uso < minUso){
            minUso = uso;
            pisoMin = i+1;
        }

        int familiaKg = 0;
        for(int x:r.noLavada) familiaKg += x;

        if(familiaKg > maxFamilia){
            maxFamilia = familiaKg;
            pisoMasFamilia = i+1;
        }

        if(familiaKg < minFamilia){
            minFamilia = familiaKg;
            pisoMenosFamilia = i+1;
        }
    }

    //--------------------------------------------------------
    // RESULTADOS FINALES
    //--------------------------------------------------------
    cout<<"\n===== RESULTADOS GENERALES =====\n";

    cout<<"Ocupacion total: "
        <<(totalUsado/totalCapacidad)*100<<" %"<<endl;

    cout<<"Piso que mas ocupa lavadora: "<<pisoMax<<endl;
    cout<<"Piso que menos ocupa lavadora: "<<pisoMin<<endl;

    cout<<"Mas ropa para familiares: Piso "
        <<pisoMasFamilia<<endl;

    cout<<"Menos ropa para familiares: Piso "
        <<pisoMenosFamilia<<endl;

    return 0;
}/*#include <iostream>
#include <vector>
using namespace std;
void ingresarNoLavada(vector<int> &solucionNoLavada,int inicio,vector<int> pesos) {
    for(int i = inicio-1; i>=0; i--) {
        solucionNoLavada.push_back(pesos[i]);
    }
}
void imprimirVector(vector<int> s) {
    for (int i = 0; i < s.size(); i++) {
        cout<<s[i]<<" ";
    }
    cout<<endl;
}
int calcularPeso(vector<int>solucionLavada) {
    int suma=0;
    for (int i = 0; i < solucionLavada.size(); i++) {
        suma += solucionLavada[i];
    }
    return suma;
}
bool  backtracking(int inicio,int n,int max,vector<int> pesos,vector<int> &solucionLavada,vector <int>&solucionNoLavada) {
    if (solucionLavada.size()+solucionNoLavada.size()==n) {
        return true ;
    }
    if (calcularPeso(solucionLavada)>max) return false;
    if (calcularPeso(solucionLavada)<max) {
        solucionLavada.push_back(pesos[inicio]);
        if (backtracking(inicio+1,n,max,pesos,solucionLavada,solucionNoLavada)) {
             return true;
         }
        solucionNoLavada.push_back(pesos[inicio]);
        solucionLavada.pop_back();
        if (backtracking(inicio+1,n,max,pesos,solucionLavada,solucionNoLavada))
            return true;
    }
    return false;
}

int main() {
    int tablaUno[5][3]={
        6,50,5,
        7,50,6,
        4,50,8,
        5,50,5,
        2,50,9
    };
    vector<vector<int>> tablaDos={
        {14,11,10,19,14,11},
        {20,11,11,10,15,17,8},
        {15,16,15,16},
        {11,4,19,12,10},
        {18,12}
    };
    int indice=0;
    vector<vector<int>> ropaLavada;
    vector<vector<int>> ropaNoLavada;
    for (vector<int> v:tablaDos) {
        int inicio=0;
        vector<int>mejorSolucionLavada;
        vector<int>mejorSolucionNoLavada;
        while (true){
            vector<int>solucionLavada;
            vector<int>solucionNoLavada;
            ingresarNoLavada(solucionNoLavada,inicio,tablaDos[indice]);
            if (backtracking(inicio,tablaUno[indice][0],tablaUno[indice][1],tablaDos[indice],solucionLavada,solucionNoLavada)) {
                if (calcularPeso(mejorSolucionLavada)<calcularPeso(solucionLavada) or  calcularPeso(mejorSolucionLavada)==calcularPeso(solucionLavada)
                    and calcularPeso(mejorSolucionNoLavada)>calcularPeso(solucionNoLavada)) {
                    mejorSolucionNoLavada=solucionNoLavada;
                    mejorSolucionLavada=solucionLavada;
                    ropaLavada.erase(ropaLavada.begin()+indice);
                    ropaNoLavada.erase(ropaLavada.begin()+indice);
                    ropaLavada.push_back(mejorSolucionLavada);
                    ropaNoLavada.push_back(mejorSolucionNoLavada);
                }
            }
            else {
                inicio++;
                if (inicio==tablaUno[indice][0]) break;
            }
        };
        indice++;
    }
    for (vector<int> s:ropaLavada) {
        imprimirVector(s);
    }

    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}*/