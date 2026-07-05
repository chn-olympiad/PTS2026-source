#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5e2 + 10;

int n;
vector<int> adj[N];

int c,T;

void dfs(int u, int pa) {

}

void solve() {
    for(int i=0;i<N;i++) {
        adj[i].clear();
    }

    cin >> n;

    for(int i=1;i<=n-1;i++) {
        int u,v; cin>>u>>v;
        adj[u].push_back(v);
    }

    cout << 0 << "\n" ;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    cin >> c >> T;

    while(T--) {
        solve();
    }
    
    return 0;
}