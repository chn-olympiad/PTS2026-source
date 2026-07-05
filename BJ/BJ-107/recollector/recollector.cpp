#include <bits/stdc++.h>
using namespace std;
const long long mod = 998244353;
#define MAXN 5005
long long ksm(long long a,long long b){
    long long ans = 1;
    for(; b; b >>= 1){
        if(b & 1) ans = (ans * a) % mod;
        a = (a * a) % mod;
    }
    return ans;
}
int n;
long long p[MAXN][MAXN];
vector<int> edge[MAXN];
int fa[MAXN];
long long siz[MAXN];
long long gai[MAXN];//qing bian de gai lv
long long ke[MAXN],ke2[MAXN];//lin shi shu zu
long long ni[MAXN << 2];
void init(){
    for(int i = 0; i <= n; i++){
        for(int j = 0; j <= n; j++) p[i][j] = 0;
    }
    for(int i = 0; i <= n; i++){
        int now = edge[i].size();
        for(int j = 0; j < now; j++) edge[i].pop_back();
    }
    for(int i = 0; i <= n; i++) fa[i] = 0;
    for(int i = 0; i <= n; i++) siz[i] = 0;
    for(int i = 0; i <= n; i++) gai[i] = 0;
}
void dfs(int now,int f){
    fa[now] = f;
    siz[now] = 1;
    for(int v : edge[now]){
        if(v == f) continue;
        dfs(v,now);
        siz[now] += siz[v];
    }
}
void poufen(int nown){
    int cnt = 0;
    for(int v : edge[nown]){
        if(v == fa[nown]) continue;
        poufen(v);
        cnt++;
    }
    if(!cnt){p[nown][1] = 1; return ;}
    for(int v : edge[nown]){//di v tiao bian
        if(v == fa[nown]) continue;
        int maxn = 0;
        for(int j = 0; j <= siz[nown]; j++) ke[j] = ke2[j] = 0;
        for(int vv : edge[nown]){
            if(vv == v || vv == fa[nown]) continue;
            for(int k = 1; k <= siz[vv]; k++){
                if(!p[vv][k]) continue;
                if(maxn == 0) ke2[k] = p[vv][k];
                else{
                    for(int now = 1; now <= maxn; now++) ke2[now + k] = (ke2[now + k] + (ke[now] * p[vv][k]) % mod) % mod;
                }
            }
            maxn = maxn + siz[vv]; 
            for(int now = 0; now <= maxn; now++) ke[now] = ke2[now],ke2[now] = 0;
        }
        // cerr << now << " " << v << ":" ;
        // for(int now = 0; now <= maxn; now++) cerr << ke[now] << " ";
        // cerr << endl;
        if(maxn == 0) ke[0] = 1;
        for(int k = 1; k <= siz[v]; k++){
            if(!p[v][k]) continue;
            for(int now = 0; now <= maxn; now++){
                long long ji = k; ji %= mod;
                ji = ji * ni[k+now]; ji %= mod;
                ji = ji * ke[now]; ji %= mod;
                gai[v] = (gai[v] + (ji * p[v][k]) % mod) % mod;
                p[nown][k+1] = (p[nown][k+1] + (p[v][k] * ji) % mod) % mod; 
            }
        }
        // for(int k = 1; k <= siz[v]; k++){
        //     p[now][k + 1] = (p[now][k+1] + (p[v][k] * gai[v]) % mod) % mod;
        // }
    }
    return ;
}
void solve()
{
    scanf("%d",&n);
    init();
    for(int i = 1; i < n; i++){
        int u,v; scanf("%d%d",&u,&v);
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    dfs(1,0);
    // for(int i = 1; i <= n; i++) cerr << fa[i] << " "; cerr << endl;
    poufen(1);
    long long ans = 0;
    //  for(int i = 1; i <= n; i++){
    //      cerr << i << "  ";
    //      for(int j = 1; j <= n; j++) cerr << p[i][j] << " ";
    //      cerr << endl;
    //  }
    //  for(int i = 1; i <= n; i++) cerr << siz[i] << " ";
    //  cerr << endl;
    for(int i = 2; i <= n; i++){
        ans = (ans + ((1LL-gai[i] + mod) * siz[i]) % mod) % mod;
    }
    printf("%lld\n",ans);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t; scanf("%d%d",&c,&t);
    for(int i = 0; i <= 20000; i++) ni[i] = ksm(i,mod-2);
    while(t--) solve();
    return 0;
}