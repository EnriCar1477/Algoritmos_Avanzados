#include <iostream>
#define N 4
#define M 5
using namespace std;
bool asignarEspacioUnaSolucion(int nivelProducto,int *productos,int *espacio,int *respuesta) {
    if (nivelProducto==N) {
        return true;
    }
    for (int i=0;i<M;i++) {
        if (productos[nivelProducto]<=espacio[i]) {
            espacio[i]-=productos[nivelProducto];
            respuesta[i]+=productos[nivelProducto];
            if (asignarEspacioUnaSolucion(nivelProducto+1,productos,espacio,respuesta)) return true;
            espacio[i]+=productos[nivelProducto];
            respuesta[i]-=productos[nivelProducto];
        }
    }
    return false;
}
void asignarEspacioTodasSoluciones(int nivelProducto,int *productos,int *espacio,int *respuesta) {
    if (nivelProducto==N) {
        for (int i=0;i<M;i++) {
            cout<<respuesta[i]<<" ";
        }
        cout<<endl;
        return;
    }
    for (int i=0;i<M;i++) {
        if (productos[nivelProducto]<=espacio[i]) {
            espacio[i]-=productos[nivelProducto];
            respuesta[i]+=productos[nivelProducto];
            asignarEspacioTodasSoluciones(nivelProducto+1,productos,espacio,respuesta);
            espacio[i]+=productos[nivelProducto];
            respuesta[i]-=productos[nivelProducto];
        }
    }
    /*}
    }

    if (productos[nivelProducto]>espacio[nivelEspacio]) {
        asignarEspacio(nivelProducto,nivelEspacio+1,productos,espacio,respuesta);
        asignarEspacio(nivelProducto+1,nivelEspacio,productos,espacio,respuesta);
    }

    if (productos[nivelProducto]<espacio[nivelEspacio]) {
        respuesta[nivelEspacio]=productos[nivelProducto];
        espacio[nivelEspacio]=espacio[nivelEspacio]-productos[nivelProducto];
        asignarEspacio(nivelProducto+1,nivelEspacio,productos,espacio,respuesta);
        respuesta=0;
        espacio[nivelEspacio]+=productos[nivelProducto];
    }*/

}

int main() {
    int productos[N]={2,3,1,4};
    int espacio[M]={3,2,5,1,3};
    int respuesta[M]={0};
    //todas las soluciones
    //asignarEspacioTodasSoluciones(0,productos,espacio,respuesta);
    if (asignarEspacioUnaSolucion(0,productos,espacio,respuesta)) {
        for (int i=0;i<M;i++) {
            cout<<respuesta[i]<<" ";
        }
    };
    return 0;
}

/*void unaRespuesta(int cantidadP,int iP,int iE,int *respuesta,int *espacio,int *productos,int pesoGuardar) {
    if (iP==cantidadP) {
        //imprimirRespuesta(respuesta);
        return;
    }
    pesoGuardar+=productos[iP];
    if (pesoGuardar==espacio[iE]) {
        int valorAux=espacio[iE];
        respuesta[iE]=pesoGuardar;
        pesoGuardar=0;
        unaRespuesta(cantidadP,iP+1,iE+1,respuesta,espacio,productos,pesoGuardar);
        respuesta[iP]=0;
    }
    if (productos[iP]<espacio[iE]) {

    }
}
int main() {
    int productos[4]={2,3,1,4};
    int espacio[5]={3,2,5,1,3};
    int respuesta[5]{0};
    int iP=0,iE=0;
    unaRespuesta(4,iP,iE,respuesta,espacio,productos,0);
    return 0;
}*/