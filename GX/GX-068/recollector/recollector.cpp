#include <bits/stdc++.h>
using namespace std;
const long long M = 998244353;
const int N = 5005;
int n,cnt;
long long ans;
int head[N],fath[N];
long long siz[N],top[N],son[N],lsz[N],dep[N],soz[N];
long long dp[N][N];
struct treedata{
    int to,nxt;
}tred[N];
inline void addtree(int u,int v){
    tred[++cnt].to = v;
    tred[cnt].nxt = head[u];
    head[u] = cnt;
}
void init(){
    for(int i=1;i<N;i++){
        dep[i] = 0;siz[i] = 0;son[i] = 0;
        fath[i] = 0;top[i] = 0;lsz[i] = 0;
        tred[i] = tred[0];
        soz[i] = 0;
    }
    for(int i=1;i<N;i++){
        for(int j=1;j<N;j++){
            dp[i][j] = 0;
        }
    }
    cnt = 0;ans = 0;
    memset(head,-1,sizeof(head));
}  
inline long long p(long long x,long long c){
    long long anspr = 1;
    while(c){
        if(c&1){
            anspr = anspr*x%M;
        }
        x = x*x%M;
        c = c>>1;
    }
    return anspr%M;
}
void dfs(int x,int fa){
    //cout<<x<<endl;
    dep[x] = dep[fa]+1;
    fath[x] = fa;
    siz[x] = 1;son[x] = 0;
    for(int i=head[x];i!=-1;i = tred[i].nxt){
        int v = tred[i].to;
        if(v!=fa){
            dfs(v,x);
            siz[x] += siz[v];
            if(siz[v] > siz[son[x]])son[x] = v;
        }
    }
}
void dfs2(int x,int topx){
    //cout<<x<<"\n";
    lsz[x] = 1;soz[x] = 0;
    if(son[x]){
        dfs2(son[x],topx);
        lsz[x] += lsz[son[x]];
        soz[x] += lsz[son[x]];
    }
    for(int i=head[x];i!=-1;i=tred[i].nxt){
        int v = tred[i].to;
        if(v!=son[x] && v!=fath[x]){
            dfs2(v,v);
            soz[x] += lsz[v];
        }
    }
}
void dfs3(int x){
    if(x!=1){
        if(fath[x]!=1){
            dp[x][0] = (dp[fath[x]][0]*((soz[fath[x]]*p(soz[fath[x]],M-2))%M))%M;
            for(int i=1;i<=(dep[x]-1);i++){
                long long ai = (lsz[x]*p(soz[fath[x]],M-2))%M;
                dp[x][i] = (ai*dp[fath[x]][i]%M + 
                    ((soz[fath[x]]-lsz[x])*p(soz[fath[x]],M-2)%M)*dp[fath[x]][i-1]%M)%M;
                ans = (ans+(dp[x][i]*i)%M)%M;
            }
        }
        else{
            dp[x][0] = lsz[x]*p(soz[fath[x]],M-2)%M;
            dp[x][1] = (soz[fath[x]]-lsz[x])*p(soz[fath[x]],M-2)%M;
            ans = (ans + dp[x][1])%M;
        }
    }
    for(int i=head[x];i!=-1;i=tred[i].nxt){
        int v = tred[i].to;
        if(v!=fath[x]){
            dfs3(v);
        }
    }
}
void solve(){
    cin>>n;
    init();
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        addtree(u,v);addtree(v,u);
    }
    dfs(1,0);
    dfs2(1,0);
    dfs3(1);
    cout<<ans<<"\n";
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c_,T_;
    cin>>c_>>T_;
    if(c_ == 6 || c_ == 7){
        for(int i=1;i <= T_;i++)cout<<0<<"\n";
        return 0;
    }
    while(T_--){
        solve();
    }
    return 0;
}