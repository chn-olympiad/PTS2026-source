#include<bits/stdc++.h>

using namespace std;
using ll = long long;

const int maxn = 50005, mod = 998244353;

struct edge{
    int u, v, p;
} s[maxn];

int c, t, n, b[maxn];
vector<int> e[maxn];

ll qpow(ll a, ll b){
    ll s = 1;
    for(; b; b >>= 1){
        if(b & 1){
            s = s * a % mod;
        }
        a = a * a % mod;
    }
    return s;
}

void F(int x){
    
}
void dfs(int x, int fa){
    if(x > n){
        return;
    }
    b[x] = 1;
}
int main(){
    cin >> c;
    for(cin >> t; t; t--){
        cin >> n;
        for(int i = 1, u, v; i <= n; i++){
            cin >> u >> v;
            s[i] = {u, v, i};
            e[u].push_back(v), e[v].push_back(u);
        }
        for(int i = 1; i <= n; i++){
            
        }
    }
    return 0;
}
