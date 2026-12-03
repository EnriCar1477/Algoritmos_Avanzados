#include <iostream>
#include <vector>
using namespace std;

void backtracking(int equipos[], int n,
                  int nivel,
                  string sol){

    //--------------------------------------------------------
    // CASO BASE:
    // Si se procesaron todos los equipos
    //--------------------------------------------------------
    if(nivel == n){
        cout << sol << endl;
        return;
    }

    //--------------------------------------------------------
    // PASO 1: CONTINUAR EL MISMO GRUPO
    //--------------------------------------------------------
    backtracking(equipos, n,
                 nivel + 1,
                 sol + char(equipos[nivel] + '0'));

    //--------------------------------------------------------
    // PASO 2: CREAR NUEVO GRUPO
    //--------------------------------------------------------
    backtracking(equipos, n,
                 nivel + 1,
                 sol + " " + char(equipos[nivel] + '0'));
}


int main(){

    int equipos[] = {4,5,9,2};
    int n = 4;

    /*
    Iniciamos con el primer equipo ya colocado,
    porque antes del primero no puede existir separación.
    */

    string inicio = "";
    inicio += char(equipos[0] + '0');

    backtracking(equipos, n, 1, inicio);

    return 0;
}
/*void backtrakingGrupo(string inicio,int n,int *equipos) {
    if (inicio)
}
int main() {
    int equipos[4]={4,5,9,2};
    int n=4;
    string inicio="";
    inicio=char(equipos[0]+'0');
    backtrakingGrupo(inicio,n,equipos);
    return 0;*/
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
