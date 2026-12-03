#include <iostream>
#define N 4
using namespace std;
void solve(int w,int v[N],int weights[N]) {
    int dp[N+1][w+1];
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= w; j++) {
            dp[i][j]=0;
        }
    }
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= w; j++) {
            int value = v[i-1];
            int weight = weights[i-1];
            if (weight <= j) {
                dp[i][j] = max(dp[i-1][j], dp[i-1][j-weight]+ value);
            }
            else {
                dp[i][j] = dp[i-1][j];
            }

        }
    }
}
int main() {
    int weight[N]={2,1,3,2};
    int v[N]={12,10,20,25};
    int w=5;
    solve(w,v,weight);

    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}