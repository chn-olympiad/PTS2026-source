#include <bits/stdc++.h>
#define ll long long
#define fin(str) freopen(str,"r",stdin)
#define fout(str) freopen(str,"w",stdout)
using namespace std;

const int maxn=5e3+5;
const int mod=998244353;
inline ll poww(ll x,int y){
    ll res=1;
    while (y){
        if (y&1) res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
inline ll getinv(ll x) {return poww(x,mod-2); }

int Tc,T,n,dis[maxn],siz[maxn],fa[maxn];
ll ans,inv[maxn];
vector<int> G[maxn];

inline void dfs(int x,int f){
    fa[x]=f;
    dis[x]=1;
    siz[x]=1;
    for (int i=0;i<G[x].size();i++){
        int v=G[x][i];
        if (v==f) continue;
        dfs(v,x);
        dis[x]=max(dis[x],dis[v]+1);
        siz[x]+=siz[v];
    }
}
ll P[maxn],pl[maxn][maxn];
inline void div(int l,int r,int rt,int lim){
    //printf("div %d %d %d %d\n",l,r,rt,lim);
    //for (int i=lim+1;i<=siz[rt];i++) if (P[i]) printf("%d \n",lim),assert(0);
    if (l>r) return ;
    if (l==r){
        int v=G[rt][l];
        if (v==fa[rt]) return ;

        ll ps=0;
        for (int i=1;i<=dis[v];i++){
            for (int sum=max(0,(int)G[rt].size()-2);sum<=lim;++sum){
                ll add=pl[v][i]*P[sum]%mod*i%mod*inv[sum+i]%mod;
                ps+=add;
                pl[rt][i+1]+=add;
            }
        }
        ans=(ans+(mod+1-ps%mod)*siz[v])%mod;

        return ;
    }
    int mid=(l+r)>>1;
    vector<ll> tmp; for (int i=0;i<=lim;i++) tmp.push_back(P[i]);

    int lim2=lim;
    for (int i=l;i<=mid;i++){
        int v=G[rt][i];
        if (v==fa[rt]) continue;
        lim2+=dis[v];
        for (int j=lim2;~j;--j){
            P[j]=0;
            for (int k=1;k<=dis[v];++k){
                P[j]=(P[j]+P[j-k]*pl[v][k])%mod;
            }
        }
    }
    div(mid+1,r,rt,lim2);

    for (int i=lim+1;i<=lim2;i++) P[i]=0;
    lim2=lim;
    for (int i=0;i<=lim;i++) P[i]=tmp[i];
    for (int i=mid+1;i<=r;i++){
        int v=G[rt][i];
        if (v==fa[rt]) continue;
        lim2+=dis[v];
        for (int j=lim2;~j;j--){
            P[j]=0;
            for (int k=1;k<=dis[v] && j-k>=0;++k){
                P[j]=(P[j]+P[j-k]*pl[v][k])%mod;
            }
        }
    }
    div(l,mid,rt,lim2);
    for (int i=0;i<=lim2;i++) P[i]=0;
}
inline void calc(int x){
    if (G[x].size()==1 && x!=1){
        pl[x][1]=1;
        return ;
    }
    for (int i=0;i<G[x].size();i++){
        int v=G[x][i];
        if (v!=fa[x]) calc(v);
    }
    //for (int i=0;i<=siz[x];++i) P[i]=0;
    P[0]=1;
    div(0,(int)G[x].size()-1,x,0);
    for (int i=1;i<=dis[x];i++) if (pl[x][i]>=mod) pl[x][i]%=mod;
}

inline void solve(){
    scanf("%d",&n);
    for (int i=1;i<=n;i++) G[i].clear();
    for (int i=1,x,y;i<n;i++) scanf("%d%d",&x,&y),G[x].push_back(y),G[y].push_back(x);

    dfs(1,0);
    for (int i=1;i<=n;i++) for (int j=1;j<=dis[i];j++) pl[i][j]=0;
    ans=0,calc(1);
    printf("%lld\n",ans);

    //printf("check %lld\n",(61*getinv(12)+17*getinv(7))%mod);
}

int main(){
    fin("recollector.in");
    fin("recollector.out");

    for (int i=1;i<=5000;i++) inv[i]=getinv(i);

    scanf("%d%d",&Tc,&T);
    while (T--) solve();

    return 0;
}
