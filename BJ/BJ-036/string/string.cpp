#include <bits/stdc++.h>
using namespace std;
const int MAXN = 55, MAXK = 2005;
int n, K;
string s;
namespace sub1{
    string t;
    void solve(){
        t.resize(16);
        for (int len = n; len <= 15; len++){
            for (int S = 0; S < (1 << len); S++){
                for (int i = 1; i <= len; i++){
                    t[i] = ((S >> (i - 1)) & 1) + '0';
                }
                bool flag = false;
                for (int i = 1; i <= len - n + 1; i++){
                    bool now = true;
                    for (int j = 1; j <= n; j++){
                        now &= t[i + j - 1] == s[j];
                    }
                    flag |= now;
                }
                if (!flag){
                    continue;
                }
                int cnt = 0;
                for (int i = 1; i <= len; i++){
                    int type = 0;
                    for (int j = 1; j <= min(n, len - i + 1); j++){
                        if (type == 1){
                            cnt++;
                        }else if (t[i + j - 1] < s[j]){
                            type = 1;
                            cnt++;
                        }else if (t[i + j - 1] == s[j]){
                            cnt += j != n;
                        }else{
                            type = -1;
                            break;
                        }
                    }
                    if (type == 1){
                        for (int j = n + 1; j <= len - i + 1; j++){
                            cnt++;
                        }
                    }
                }
                if (cnt == K){
                    for (int i = 1; i <= len; i++){
                        cout << t[i];
                    }
                    cout << '\n';
                    return;
                }
            }
        }
        cout << "Impossible\n";
    }
};
namespace sub2{
    int f[MAXK], from[MAXK];
    void print(int x){
        for (int i = 1; i <= x; i++){
            cout << '0';
        }
    }
    void solve(){
        memset(f, 0x3f, sizeof(f));
        f[0] = 0;
        for (int i = 1; i <= n - 1; i++){
            int cnt = i * (i + 1) / 2;
            for (int j = cnt; j <= K; j++){
                if (f[j] > f[j - cnt] + i + 1){
                    f[j] = f[j - cnt] + i + 1;
                    from[j] = i;
                }
            }
        }
        int ans = 1e9, pos, lst;
        for (int x = n; x <= K; x++){
            int cnt = n * (n - 1) / 2 + (x - n + 1) * (n - 1);
            // cout << x << ' ' << cnt << ' ' << K << ' ' << x + f[K - cnt] << endl;
            if (cnt > K){
                break;
            }
            if (ans > x + f[K - cnt]){
                ans = x + f[K - cnt];
                pos = x;
                lst = K - cnt;
            }
        }
        if (ans == 1e9){
            cout << "Impossible\n";
            return;
        }
        print(pos);
        while (lst){
            int x = from[lst];
            cout << '1';
            print(x);
            lst -= x * (x + 1) / 2;
        }
        cout << '\n';
    }
};
namespace sub3{
    int f[MAXK][MAXK][2], g[MAXK][MAXK][2];
    void print(int x){
        for (int i = 1; i <= x; i++){
            cout << '1';
        }
    }
    void solve(){
        memset(f, -1, sizeof(f));
        f[0][0][0] = 1;
        int ans = 1e9;
        int pos = 0, lsti = 0, lstk = 0;
        for (int i = 0; i <= K; i++){
            int cnt = 0;
            for (int x = 0; x <= K; x++){
                if (x > 0){
                    if (x < n){
                        cnt += i + x;
                    }else{
                        cnt += n - 1;
                    }
                }
                if (cnt > K){
                    break;
                }
                if (f[i][K - cnt][1] != -1 || (f[i][K - cnt][0] != -1 && x >= n)){
                    if (ans > x + i){
                        pos = x;
                        ans = x + i;
                    }
                    lsti = i;
                    lstk = K - cnt;
                }
            }
            //0+x*1
            cnt = i + 1;
            for (int x = 0; x <= K; x++){
                if (x > 0){
                    if (x < n){
                        cnt += i + x;
                    }else{
                        cnt += n - 1;
                    }
                    cnt++;
                }
                if (cnt > K){
                    break;
                }
                for (int y = 0; y <= K - cnt; y++){
                    for (int s = 0; s < 2; s++){
                        f[i + x + 1][y + cnt][(x >= n) | s] = x;
                        g[i + x + 1][y + cnt][(x >= n) | s] = y;
                    }
                }
            }
        }
        if (ans == 1e9){
            cout << "Impossible\n";
        }else{
            print(pos);
            int s = 1;
            if (pos >= n){
                s = 0;
            }
            while (lsti){
                int x = f[lsti][lstk][s], y = g[lsti][lstk][s];
                if (x == -1 && s == 0){
                    x = f[lsti][lstk][1], y = g[lsti][lstk][1];
                }
                assert(x != -1);
                cout << '0';
                print(x);
                lsti -= x + 1;
                lstk = y;
                if (x >= n){
                    s = 0;
                }
            }
        }
    }
};
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int C, T;
    cin >> C >> T;
    while (T--){
        cin >> n >> K;
        cin >> s;
        s = " " + s;
        if (C <= 3){
            sub1::solve();
        }else if (C <= 6){
            sub2::solve();
        }else if (C <= 9){
            sub3::solve();
        }
    }   
    return 0;
}