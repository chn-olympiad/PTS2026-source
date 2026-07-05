#include <bits/stdc++.h>
using namespace std;

const int N = 250 + 12;

int c, n, m, Arr[N], Brr[N], Crr[N], Ans[N];
bool chk;

void dfs(int x){
    if(chk) return;
    if(x > n - m){
        int l = n + 1, r = 2 * n;
        for(int i = 1; i <= n; i ++) Crr[i + n] = Arr[i];
        for(int i = 1; i <= n - m; i ++){
            if(Ans[i] == 1){
                int x = Crr[l] ^ Crr[l + 1]; l += 2;
                Crr[++ r] = x;
            }else{
                int x = Crr[r] ^ Crr[r - 1]; r -= 2;
                Crr[-- l] = x;
            }
        }
        bool flg = true;
        for(int i = 1; i <= m; i ++){
            if(Brr[i] != Crr[l + i - 1]){
                flg = false; return;
            }
        }
        if(flg){
            chk = true;
            cout << "Yes\n";
            for(int i = 1; i <= n - m; i ++) cout << Ans[i] << ' ';
            cout << '\n';
        }
        return;
    }
    Ans[x] = 1; dfs(x + 1);
    Ans[x] = 2; dfs(x + 1);
    Ans[x] = 0;
}

void solve(){
    cin >> n >> m;
    for(int i = 1; i <= n; i ++) cin >> Arr[i];
    for(int i = 1; i <= m; i ++) cin >> Brr[i];
    if(n == m){
        bool flg = true;
        for(int i = 1; i <= n; i ++){
            if(Arr[i] != Brr[i]){
                flg = false; break;
            }
        }
        if(flg){
            cout << "Yes\n";
            cout << '\n';
        }
        else cout << "No\n";
        return;
    }
    if(c == 3 || m == 1){
        int x = 0;
        for(int i = 1; i <= n; i ++) x ^= Arr[i];
        if(x == Arr[1]){
            cout << "Yes\n";
            for(int i = 1; i < n; i ++) cout << 1 << ' ';
            cout << '\n';
        }else cout << "No\n";
    }else if(c <= 2){
        chk = false;
        dfs(1);
        if(!chk) cout << "No\n";
    }else if(c >= 7 && c <= 11){
        if((n - m) % 3 != 0){
            cout << "No\n"; return;
        }
        bool flg = true;
        for(int i = 1; i < m; i ++){
            if(Arr[i] != Brr[i]){
                flg = false; break;
            }
        }
        if(!flg){
            cout << "No\n"; return;
        }
        int x = 0;
        for(int i = m; i <= n; i ++) x ^= Arr[i];
        if(x != Brr[m]) cout << "No\n";
        else{
            cout << "Yes\n";
            while(n > m){
                cout << "2 2 1 "; n -= 3;
            }
            cout << '\n';
        }
    }
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int T = 1; cin >> c >> T;
    while(T --) solve();
}