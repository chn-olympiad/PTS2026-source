#include<bits/stdc++.h>
using namespace std;
const int maxn = 1005;
int n;
int dp[maxn][2];
int main() {
    freopen("temp.out", "w", stdout);
    cin >> n;
    dp[1][0] = 1;
    for (int i = 2; i <= n; i++) {
        for (int j = 1; j < i; j++)
            if (dp[j][0] && dp[i - j][0]) dp[i][1] = 1;
        for (int j = 1; j < i; j++)
            if (dp[j][1] && dp[i - j][1]) dp[i][0] = 1;
    }
    for (int i = 1; i <= n; i++) cout << dp[i][0] << ' ' << dp[i][1] << endl;
    return 0;
}