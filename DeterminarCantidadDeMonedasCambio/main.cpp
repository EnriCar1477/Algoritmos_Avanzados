#include <iostream>
using namespace std;
// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    int valor;
    int monedas[3]{2,5,10};
    valor=19;
    int dp[4][valor+1];
    for(int i=0;i<valor+1;i++) {
        dp[0][i]=0;
    }
    for(int i=0;i<4;i++) {
        dp[i][0]=0;
    }
    for(int i=1;i<4;i++) {
        for(int j=1;j<=valor;j++) {
            if (j>=monedas[i-1]) {
                if (j%monedas[i-1]==0) {
                    dp[i][j]=j/monedas[i-1];
                }else {
                    int auxiliar=j%monedas[i-1];
                    if (dp[i-1][auxiliar]!=0 ) {
                        dp[i][j]=dp[i-1][auxiliar]+j/monedas[i-1];
                    }else dp[i][j]=0;
                }
            }else {
                dp[i][j]=dp[i-1][j];
            }
        }
    }
    for(int i=0;i<4;i++) {
        for(int j=0;j<valor+1;j++) {
            cout<<dp[i][j]<<" ";
        }
        cout<<endl;
    }
    cout<<dp[3][valor]<<endl;
    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}