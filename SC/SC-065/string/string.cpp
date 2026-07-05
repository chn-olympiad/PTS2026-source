#include<bits/stdc++.h>
using namespace std;
const int N = 210, K = 3000;
int c, T;
int n, k;
string s;

namespace BF{
    bool check(int len, string &res){
        int cnt = 0;
        for(int i = 0; i < len; i++){
            for(int j = i; j < len; j++){
                if(res[j] > s[j - i]) break;
                else if(res[j] < s[j - i]){cnt += len - j; break;}
                if(j - i + 1 == n) break;
                else cnt++;
            }
        }
        bool flag = 0;
        for(int i = 0; i < len; i++){
            if(i + n > len) break;
            bool cur = 1;
            for(int j = i; j <= i + n - 1; j++)
                if(res[j] != s[j - i]){cur = 0; break;}
            flag |= cur;
        }
        return (cnt == k) && (flag);
    }
    void solve(){
        for(int i = 1; i <= 15; i++){
            if(i < n) continue;
            for(int j = 0; j < (1 << i); j++){
                string res;
                for(int t = i; t >= 1; t--) res += (j & (1 << (t - 1))) ? '1' : '0';
                if(check(i, res)){
                    cout << res << endl;
                    return ;
                }
            }
        }
        cout << "Impossible" << endl;
    }
}

namespace Special_A{
    int f[K], pos[K];
    void solve(){
        string res = s; int cnt = n * (n + 1) / 2 - 1, cur = n;
        if(cnt > k){
            cout << "Impossible" << endl;
            return ;
        }
        if(n == 1 && k != 0){
            cout << "Impossible" << endl;
            return ;
        }
        memset(f, 0x3f, sizeof(f));
        f[0] = -1, k -= cnt;
        for(int i = 1; i <= k; i++)
            for(int j = 1; j < n && j * (j + 1) / 2 <= i; j++){
                if(f[i - j * (j + 1) / 2] + j + 1 < f[i])
                    f[i] = f[i - j * (j + 1) / 2] + j + 1, pos[i] = j;
            }
        int best = 0, len = 1e9;
        for(int i = 0; i <= k / (n - 1); i++){
            int cur = i + f[k - i * (n - 1)] + 1;
            if(cur < len) len = cur, best = i;
        }
        for(int i = 1; i <= best; i++) res += '0';
        k -= best * (n - 1);
        while(k != 0){
            res += '1';
            for(int i = 1; i <= pos[k]; i++) res += '0';
            k -= pos[k] * (pos[k] + 1) / 2;
        }
        cout << res << endl;
    }
}

void solve(){
    cin >> n >> k;
    cin >> s;
    if(c >= 1 && c <= 3){
        BF::solve();
        return ;
    }
    if(c >= 4 && c <= 6){
        Special_A::solve();
        return ;
    }
}

signed main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> c >> T;
    while(T--) solve();
    return 0;
}