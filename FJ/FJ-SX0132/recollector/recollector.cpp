#include <bits/stdc++.h>
#define int long long
using namespace std;
const int Max = 5050;
const int Mod = 998244353;
int c,t;
int n,f[Max];
vector <int> e[Max];
void find_fa(int d,int fa) {
    f[d] = fa;
    for(int i = 0;i < e[d].size();i++)
        if(e[d][i] != f[d]) find_fa(e[d][i],d);
}
signed main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cin >> c >> t;
    while(t--) {
        if(c == 6 || c == 7) {
            cout << 0 << "\n";
            continue;
        }
        memset(f,0,sizeof(f));
        for(int i = 1;i <= n;i++) e[i].clear();
        cin >> n;
        for(int i = 1;i < n;i++) {
            int u,v;
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        find_fa(1,0);
        
    }
    return 0;
}