#include <iostream>
using namespace std;

const int N = 5;
const int M = 5;

int mayorValor(int matriz[5][5]) {
    int mayor=0;
    for (int i=0;i<N;i++) {
        for (int j=0;j<M;j++) {
            if (matriz[i][j]>mayor) {
                mayor=matriz[i][j];
            }
        }
    }
    return mayor;
}
bool comparar(int matrizMejorSolucion[5][5],int matrizSolucion[5][5]) {
    int M=mayorValor(matrizMejorSolucion);
    int S=mayorValor(matrizSolucion);
    if (M>=S) return false;
    else return true;
}
bool movimientoValido(int X,int Y,int dir,int c,int mov[8][2],int matrizSolucion[5][5]) {
    int auxF=X;
    int auxC=Y;
    for (int i=0;i<c;i++) {
        if ((auxF<0 || auxF>=N || auxC<0 || auxC>=M) or matrizSolucion[auxF][auxC]!=0) {
            return false;
        }
        auxF+=mov[i][0];
        auxC+=mov[i][1];
    }
}
void  cortesRobot(int inicioX,int inicioY,int n,int m,int matriz[5][5],int c,
                    int mov[8][2],int matrizMejorSolucion[5][5],int matrizSolucion[5][5]) {
    bool puedoMover=false;
    for (int i=0;i<8;i++) {
        if (movimientoValido(inicioX,inicioY,i,c,mov,matrizSolucion)) {
            int valorAgregar=mayorValor(matrizSolucion)+1;
            marcarCorte(inicioX,inicioY,c,mov,matrizSolucion,valorAgregar);
            cortesRobot(inicioX,inicioY,n,m,matriz,c,mov,matrizMejorSolucion,matrizSolucion);
        }

    }

    if (comparar(matrizMejorSolucion,matrizSolucion)) {
        for (int i=0;i<N;i++) {
            for (int j=0;j<M;j++) {
                matrizMejorSolucion[i][j]=matrizSolucion[i][j];
            }
        }
        return;
    }
    for (int i=0;i<=6;i+=2) {
        int cumple=1;
        int auxF=inicioX;
        int auxC=inicioY;
        for (int j=0;j<c;j++) {
            if ((auxF<0 || auxF>=N || auxC<0 || auxC>=M) or matrizSolucion[auxF][auxC]!=0) {
                cumple=0;
                break;
            }
            auxF+=mov[i][0];
            auxC+=mov[i][1];
        }
        if (cumple) {
            int valorAgregar=mayorValor(matrizSolucion)+1;
            for (int j=0;j<c;j++) {
                matrizSolucion[inicioX+mov[i][0]][inicioY+mov[i][1]]=valorAgregar;
                inicioX+=mov[i][0];
                inicioY+=mov[i][1];
            }
            inicioX-=mov[i][0];
            inicioY-=mov[i][1];
            for (int j=0;j<8;j++) {
                cortesRobot(inicioX,inicioY,n,m,matriz,c,mov,matrizMejorSolucion,matrizSolucion);
            }
            for (int j=0;j<c;j++) {
                matrizSolucion[inicioX][inicioY]=0;
                inicioX-=mov[i][0];
                inicioY-=mov[i][1];
            }
            inicioX+=mov[i][0];
            inicioY+=mov[i][1];
        }
    }
}

int main() {
    int mov[8][2]={};
    mov[0][0] =  1; mov[0][1] =  0;
    mov[1][0] =  1; mov[1][1] = -1;
    mov[2][0] =  0; mov[2][1] = -1;
    mov[3][0] = -1; mov[3][1] = -1;
    mov[4][0] = -1; mov[4][1] =  0;
    mov[5][0] = -1; mov[5][1] =  1;
    mov[6][0] =  0; mov[6][1] =  1;
    mov[7][0] =  1; mov[7][1] =  1;
    int n=5;
    int m=5;
    int c=3;
    int matriz[N][M];
    for (int i=0;i<n;i++) {
        for (int j=0;j<m;j++) {
            matriz[i][j]=0;
        }
    }
    int matrizMejorSolucion[N][M]{0};
    int matrizSolucion[N][M]{0};
    cortesRobot(0,0,n,m,matriz,c,mov,matrizMejorSolucion,matrizSolucion);



    return 0;
}