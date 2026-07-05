#include <bits/stdc++.h>

using namespace std;
int read(){
    int x = 0, sign = 1;
    char ch = getchar();
    for(; !isdigit(ch); ch = getchar()) if(ch == '-') sign = -1;
    for(; isdigit(ch); ch = getchar()) x = (x << 3) + (x << 1) + (ch - '0');
    return x * sign;
}
const int N = 1e5 + 5;
int n;
vector <int> g[N];
signed main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int C = read();
    n = read();
    for(int i = 1, u, v; i < n; i++){
        u = read(), v = read();
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int m = read();
    while(m--){
        int s = read(), t = read(), ox = read(), oy = read(), r = read();
        
    }
                            
    return 0;
}