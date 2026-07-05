#include<bits/stdc++.h>
using namespace std ; 
const int N = 4e5 + 10 ;
int c , n ;
vector<int> g[N] ;

int dep[N] , dfn[N] , st[N][20] , tot ; 
void dfs(int u , int f ) {
    dep[u] = dep[f] + 1 ;
    st[dfn[u] = ++ tot][0] = f ;
    for(int v : g[u] )if(v != f)dfs(v , u) ;
}
void init() {
    for(int k = 1 ;k < 20 ; k ++ )for(int i = 1 ; i + (1 << k) - 1 <= n ; i ++ ) 
        {
            int u = st[i][k - 1] , v = st[i + ( 1 << k - 1) ][k - 1] ;
            st[i][k] = dfn[u] < dfn[v] ? u : v ;
        }
}
int lca(int x ,int y) {
    if(x == y) return x;
    if((x = dfn[x]) > ( y = dfn[y]) ) swap(x, y) ;
    int len = __lg(y - x); int u = st[x + 1][len] , v = st[y - ( 1 << len) + 1][len] ;
    return dfn[u] < dfn[v] ? u : v ; 
}
int dis(int u , int v) {return dep[u] + dep[v] - 2 * dep[lca(u , v)] ;}
int main() {
    freopen("industry.in","r",stdin) ;
    freopen("industry.out","w",stdout) ;
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0) ;
    cin >> c >> n ;
    for(int i = 1 ; i < n ; i ++ ) {
        int u , v ;
         cin >> u >> v ;
         g[u].push_back(v);          g[v].push_back(u);     
    }
    if(c == 1) {
        int rt = -1 ;
        for(int i = 1 ; i <= n ; i ++ ) if(g[i].size() == n - 1) rt = i ;
        int m ;
        cin >> m ;
        for(int i = 1 ; i <= m ; i ++ ) {
            int s , t , ox , oy , r ;
            cin >> s >> t >> ox >> oy >> r ;
            vector<int> X , Y;
            if(ox) {
                if(s == t) X.push_back(s) ;
                else {
                    X.push_back(s) ; X.push_back(t) ;
                    if(s != rt && t != rt) X.push_back(rt); 
                } 
            }else X.push_back(s) ;
            if(oy) {
                if( s == t ) Y.push_back(s) ;
                else{
                    Y.push_back(s) ; Y.push_back(t) ;
                    if(s != rt && t != rt) Y.push_back(rt); 
                }
            }else Y.push_back(t) ;
            int ans = 0 ;
            for(int x : X ) for(int y : Y) {
                int fxy ;
                if(x == rt) {
                    if(y == rt) fxy = 1 ;
                    else fxy = 2 ;
                }else {
                    if(x == y) fxy = 1 ;
                    else if(y == rt) fxy = 2 ;
                    else fxy = 3; 
                } ans += fxy <= r ;
            } cout << ans<<'\n';
        }
    }
    if(c == 2) {
        dfs( 1 , 0  ); init() ;
        int m ;
        cin >> m ;
        for(int i = 1 ; i <= m ; i ++ ) {
            int s , t , ox , oy , r ;
            cin >> s >> t >> ox >> oy >> r ;
            if(!ox && !oy) cout << (s == t ) << '\n' ;
            else if(!ox || !oy) cout << 1 << '\n';
            else {
                cout << dis(s , t) + 1 << '\n' ;
            }
        }
    }
   return 0 ;
}


// ???????renleima ???
