#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 LL;


const int N = 5005;
const int P = 998244353;
int c,T;
int n;
int dp[N];
vector<int> G[N];


int read(){
    int res = 0;
    char ch = getchar();
    while(!(ch >= '0' && ch <= '9')) ch = getchar();
    while(ch >= '0' && ch <= '9'){
        res = res*10+ch-'0';
        ch = getchar();
    }
    return res;
}
int ksm(int a, int b){
    int res = 1;
    while(b){
        if(b&1) res = 1LL*res*a%P;
        a = 1LL*a*a%P;
        b >>= 1;
    }
    return res;
}


namespace ts{
    int dep[N];
    int p[N];
    void dfs_init(int u, int fa){
        dep[u] = dep[fa]+1;
        for(int v:G[u]){
            if(v == fa) continue;
            dfs_init(v,u);
        }
    }
    int dfs_check(int u, int fa){
        if(u == 1){
            for(int v:G[u]){
                if(v == fa) continue;
                if(dfs_check(v,u) == -1) return -1;
            }
            return 1;
        }else if(G[u].size() > 1){
            dep[u] = 0;
            for(int v:G[u]){
                if(v == fa) continue;
                if(dep[u] == 0) dep[u] = dfs_check(v,u);
                else if(dep[u] != dfs_check(v,u)) return -1;
            }
        }

        return dep[u];
    }
    bool check_ts(){
        memset(dep, 0, sizeof(dep));
        dfs_init(1, 0);
        if(dfs_check(1, 0) != -1) return 1;
        // for(int i = 1; i <= n; i++) printf("%d ", dep[i]);
        puts("");
        return 0;
    }

    void dfs(int u, int fa){
        dep[u] = 1;
        ll tot = 0;
        for(int v:G[u]){
            if(v == fa) continue;
            dfs(v,u);
            dep[u] = max(dep[u], dep[v]+1);
            tot = 1LL*(tot+dep[v])%P;
        }
        for(int v:G[u]){
            if(v == fa) continue;
            p[v] = 1LL*dep[v]*ksm(tot, P-2)%P;
        }
    }

    void dfs2(int u, int fa){
        for(int v:G[u]){
            if(v == fa) continue;
            dp[v] = 1LL*(1LL*p[v]*dp[u]%P+1LL*(P+1-p[v])%P*(dp[u]+1))%P;
            dfs2(v,u);
        }
    }

    void solve(){
        dfs(1, 0);
        dfs2(1, 0);
        int ans = 0;
        for(int i = 1; i <= n; i++) ans = 1LL*(ans+dp[i])%P;
        printf("%d\n", ans);
    }
}
int flag_subtaskA;
namespace subtaskA{
    void solve(){
        puts("0");
    }
}


int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    c = read(), T = read();


    while(T--){

        flag_subtaskA = 1;

        n = read();
        for(int i = 1; i <= n; i++) G[i].clear();
        for(int i = 1, u, v; i < n; i++){
            if(u != i || v != i+1) flag_subtaskA = 0;
            u = read(), v = read();
            G[u].push_back(v);
            G[v].push_back(u);
        }
        
        if(flag_subtaskA) subtaskA::solve();
        else if(ts::check_ts()) ts::solve(); 

    }
}