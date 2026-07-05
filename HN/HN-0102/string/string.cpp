#include<bits/stdc++.h>
#define int long long
using namespace std;
int c, q, n, k, flg, f[3005], g[3005], dp[3005];
string s, t, ans;
void dfs(int step, int maxn){
    if(flg){
        return;
    }
    if(step > maxn){
        int sum = 0;
        for(int i = 1; i <= maxn; i++){
            int flag = 0;
            for(int j = i, k = 1; j <= maxn; j++, k++){
                if(k <= n){
                    if(t[j] < s[k]){
                        if(flag == 0){
                            flag = 1;
                        }
                    }
                    if(t[j] > s[k]){
                        if(flag == 0){
                            flag = 2;
                        }
                    }
                }
                else{
                    if(flag == 0){
                        flag = 2;
                    }
                }
                if(flag == 1 || (flag == 0 && j - i + 1 < n)){
                    sum++;
                }
            }
        }
        int cnt = 0;
        for(int i = 1; i + n - 1 <= maxn; i++){
            ans = " ";
            for(int j = i; j <= i + n - 1; j++){
                ans += t[j];
            }
            if(ans == s){
                cnt = 1;
            }
        }
        if(sum == k && cnt == 1 && !flg){
            flg = 1, ans = t.substr(1, maxn);
            cout << ans << "\n";
        }
        return;
    }
    t[step] = '0';
    dfs(step + 1, maxn);
    t[step] = '1';
    dfs(step + 1, maxn);
}
void work(){
    cin >> n >> k >> s;
    s = ' ' + s;
    if(c == 1 || c == 2 || c == 3){
        flg = 0, ans = "";
        for(int i = n; i <= 15; i++){
            t = " 000000000000000";
            dfs(1, i);
            if(flg){
                return;
            }
        }
        cout << "Impossible\n";
        return;
    }
    if(c == 4 || c == 5 || c == 6){
        if((n + 2) * (n - 1) / 2 > k){
            cout << "Impossible\n";
            return;
        }
        int m = 0; f[0] = 0;
        for(int i = 1; i <= 1000; i++){
            if(i < n){
                f[i] = i * (i + 1) / 2;
            }
            else{
                f[i] = (n - 1) * (2 * i - n + 2) / 2;
            }
            if(f[i] > k){
                m = i - 1;
                continue;
            }
        }
        memset(g, 0, sizeof(g));
        memset(dp, 0x3f, sizeof(dp));
        dp[0] = 0;
        for(int i = 1; i <= k; i++){
            for(int j = 1; j <= m && f[j] <= i; j++){
                if(dp[i] > dp[i - f[j]] + j){
                    dp[i] = dp[i - f[j]] + j, g[i] = j;
                }
            }
        }
        int pos = k;
        while(pos){
            for(int i = 1; i <= g[pos]; i++){
                cout << 0;
            }
            pos -= f[g[pos]];
            if(pos){
                cout << 1;
            }
        }
        cout << "\n";
        return;
    }
}
signed main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> c >> q;
    while(q--){
        work();
    }
    return 0;
}
