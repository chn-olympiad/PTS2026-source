#include<bits/stdc++.h>
using namespace std;
// int stt = clock();
const int N = 310;
int c, T;
int n, m, a[N], b[N];

namespace BF{
    int res[N];

    bool check(vector<int> &vec){
        for(int i = 1; i <= m; i++) if(b[i] != vec[i]) return 0;
        return 1;
    }
    bool dfs(int step, vector<int> &vec){
        if(step == n - m + 1) return check(vec);
        vector<int> nv(n - step + 2);
        for(int i = 3; i <= n - step + 1; i++) nv[i - 2] = vec[i];
        nv[n - step] = vec[1] ^ vec[2], res[step] = 1;
        if(dfs(step + 1, nv)) return 1;
        for(int i = 1; i <= n - step - 1; i++) nv[i + 1] = vec[i];
        nv[1] = vec[n - step] ^ vec[n - step + 1], res[step] = 2;
        return dfs(step + 1, nv);
    }
    void solve(){
        vector<int> vec(n + 1);
        for(int i = 1; i <= n; i++) vec[i] = a[i];
        if(dfs(1, vec)){
            cout << "Yes" << endl;
            for(int i = 1; i <= n - m; i++) cout << res[i] << " ";
            cout << endl;
        }
        else cout << "No" << endl;
    }
}

void solve(){
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) cin >> b[i];
    if(n <= 16){
        BF::solve();
        return ;
    }
    if(m == 1){
        int v = 0;
        for(int i = 1; i <= n; i++) v ^= a[i];
        if(v == b[1]){
            cout << "Yes" << endl;
            for(int i = 1; i < n; i++) cout << 1 << " \n" [i == n - 1];
        }
    }
}

signed main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> c >> T;
    while(T--) solve();
    // cerr << "time:" << 1. * (clock() - stt) / CLOCKS_PER_SEC << "s" << endl;
    return 0;
}