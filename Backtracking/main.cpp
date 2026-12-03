#include <iostream>
using namespace std;
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int empaca(int i,int n,int peso,int *paq) {
    if (i==n || peso<0) {
        return 0;
    }
    if (paq[i]==peso) return 1;
    cout<<i<<" "<<peso<<" "<<" "<<paq[i]<<endl;
    if (empaca(i+1,n,peso-paq[i],paq)) {
        return 1;
    }else {
        return empaca(i+1,n,peso,paq);
    }

}
int main() {
    int paq[]={10,5,4,2};
    int peso=16;
    int n=sizeof(paq)/sizeof(paq[0]);
    cout << empaca(0,n,peso,paq);

    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}