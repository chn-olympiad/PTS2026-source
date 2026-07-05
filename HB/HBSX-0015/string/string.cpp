#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 2e3+5;

int n, m, k;
int a[maxn];
int b[maxn];

void Main(int _c){
    cin >> n >> k;
    for(int i = 1;i <= n;i++){
        char c; cin >> c;
        a[i] = c == '1';
    }
    if(_c <= 3 && _c >= 1){
        int ans = 0;
        for(int l = n;l <= 15;l++){
            for(int i = 0;i < (1 << l);i++){
                for(int j = 1;j <= l;j++){
                    b[j] = i >> (j - 1) & 1;
                }
                bool sub = 0;
                for(int x = 1;x <= l - n + 1;x++){
                    bool fl = 1;
                    for(int y = x;y <= x + n - 1;y++){
                        if(a[y - x + 1] != b[y]) fl = 0;
                    }
                    sub |= fl;
                    if(sub) break;
                }
                if(!sub) continue;
                int cnt = 0;
                for(int x = 1;x <= l;x++){
                    for(int y = x;y <= l;y++){
                        if(y - x + 1 > n) break;
                        if(a[y - x + 1] == b[y]){
                            cnt += (y - x + 1 != n);
                        }
                        else if(a[y - x + 1] > b[y]){
                            cnt += l - y + 1;
                            break;
                        }
                        else{
                            break;
                        }
                    }
                }
                if(cnt == k){
                    for(int i = 1;i <= l;i++){
                        cout << b[i];
                    }
                    cout << '\n';
                    return ;
                }
            }
        }
        cout << "Impossible\n";
        return ;
    }
    else if(_c >= 4 && _c <= 6){
        static int f[maxn];
        static int dp[maxn][maxn], pre[maxn][maxn];
        int mx = 0;
        if(n == 1){
            cout << "Impossible\n";
            return ;
        }
        for(int i = 1;;i++){
            if(i >= n) f[i] = 1ll * (i * 2 + 2 - n) * (n - 1) / 2;
            else f[i] = 1ll * (i + 1) * i / 2;
            mx = i;
            if(f[i] > k) break;
        }
        if(k < f[n]){
            cout << "Impossible\n";
            return ;
        }
        for(int i = 1;i <= k;i++) dp[mx + 1][i] = 1e9;
        dp[mx + 1][0] = 0;
        for(int i = mx;i >= 1;i--){
            for(int j = 0;j <= k;j++) dp[i][j] = dp[i + 1][j], pre[i][j] = j;
            for(int j = f[i];j <= k;j++){
                if(dp[i][j - f[i]] >= 1e9 || j == f[i] && i < n) continue;
                if(dp[i][j] > dp[i][j - f[i]] + (i + 1)){
                    dp[i][j] = dp[i][j - f[i]] + (i + 1);
                    pre[i][j] = j - f[i];
                }
            }
        }
        int x = 1, y = k;
        bool flag = 0;
        if(dp[x][y] >= 1e9){
            cout << "Impossible\n";
            return ;
        }
        while(x <= mx){
            if(pre[x][y] == y){
                x ++;
            }
            else{
                y = pre[x][y];
                if(flag) cout << 1;
                else flag = 1;
                for(int i = 1;i <= x;i++) cout << 0;
            }
        }
        cout << '\n';
    }
    else if(_c >= 7 && _c <= 9){
    }
}

int main(){
    ios::sync_with_stdio(0);
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int _c, T;
    cin >> _c >> T;
    while(T--){
        Main(_c);
    }
}

// 30