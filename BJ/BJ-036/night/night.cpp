#include <bits/stdc++.h>
using namespace std;
const int MAXN = 255, MAXM = 255;
int n, m;
int a[MAXN], b[MAXN];
namespace sub1{
    int ans[MAXN];
    bool dfs(vector<int> f){
        if (f.size() == m){
            bool flag = true;
            for (int i = 1; i <= m; i++){
                flag &= (f[i - 1] == b[i]);
            }
            if (flag){
                cout << "Yes\n";
                for (int i = n; i > m; i--){
                    cout << ans[i] << ' ';
                }
                cout << '\n';
            }
            return flag;
        }
        vector<int> nf;
        for (int i = 2; i < f.size(); i++){
            nf.push_back(f[i]);
        }
        nf.push_back(f[0] ^ f[1]);
        ans[f.size()] = 1;
        if (dfs(nf)){
            return true;
        }
        nf.clear();
        nf.push_back(f[f.size() - 2] ^ f[f.size() - 1]);
        for (int i = 0; i < f.size() - 2; i++){
            nf.push_back(f[i]);
        }
        ans[f.size()] = 2;
        if (dfs(nf)){
            return true;
        }
        return false;
    }
    void solve(){
        vector<int> f;
        for (int i = 1; i <= n; i++){
            f.push_back(a[i]);
        }
        if (!dfs(f)){
            cout << "No\n";
        }
    }
};
namespace sub2{
    void solve(){
        int num = 0;
        for (int i = 1; i <= n; i++){
            num ^= a[i];
        }
        if (num == b[1]){
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++){
                cout << 1 << ' ';
            }
            cout << '\n';
        }else{
            cout << "No\n";
        }
    }
};
int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int C, T;
    cin >> C >> T;
    while (T--){
        cin >> n >> m;
        for (int i = 1; i <= n; i++){
            cin >> a[i];
        }
        for (int i = 1; i <= m; i++){
            cin >> b[i];
        }
        if (C <= 2){
            sub1::solve();
        }else if (C == 3){
            sub2::solve();
        }
    }
    return 0;
}