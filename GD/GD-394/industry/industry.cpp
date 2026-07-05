#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1e5 + 10;

vector <int> g[N];
int ans = 0;
int ed;
void dfs(int k, int fa, int st){
    if(k == ed) ans = st;
    for(int i : g[k]){
        if(i == fa) continue;
        dfs(i, k, st + 1);
    }
}


int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int c, n, u, v, m, s, t, ox, oy, r;
    cin >>c;
    cin >>n;
    for(int i = 1; i < n; i ++){
        cin >>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    cin >>m;
    for(int i = 1; i <= m; i ++){
        cin >>s>>t>>ox>>oy>>r;
        ed = t;
        dfs(s, 0, 1);
        if(ans <= r) cout <<"1\n";
        else cout <<"0\n";
        ans = 0;
    }

    return 0;
}