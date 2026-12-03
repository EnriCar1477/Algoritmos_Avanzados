#include <iostream>
using namespace std;
#define N 6// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main() {
    int coins[] = {0, 5, 1, 2, 10, 6, 2};
    int dp[N]{0};
    dp[0]=0;
    dp[1]=5;
    for (int i=2;i<N;i++) {
        dp[i]=max(dp[i-1],dp[i-2]+coins[i]);
    }
    for (int i=0;i<N;i++) {
        cout<<dp[i]<<" ";
    }
    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}