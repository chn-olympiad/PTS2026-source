#include<bits/stdc++.h>
#define For(i,il,ir) for(int i=(il);i<=(ir);i++)
#define Rof(i,ir,il) for(int i=(ir);i>=(il);i--)
using namespace std;
typedef long long ll;
const ll mod=998244353;
const int maxn=5005;

int n;
vector<int> ve[maxn];

ll inv[maxn];
ll qp(ll x,ll b){
    ll res=1ll;
    while(b){
        if(b&1) res=res*x%mod;
        x=x*x%mod; b>>=1;
    }return res;
}
ll getinv(ll x){ return qp(x,mod-2); }
void qadd(ll &x,ll y){ x=(x+y>=mod)?(x+y-mod):(x+y); }
void qmin(ll &x,ll y){ x=(x<y)?(x-y+mod):(x-y); }

bool tag[25];
int len[25],hv[25],pa[25];
void init(int u,int fa){
    pa[u]=fa;
    for(int v:ve[u]) if(v^fa) init(v,u);
}
ll resp,ress;
void chk(int u,int fa){
    int sum=0;
    for(int v:ve[u]) if(v^fa) chk(v,u),sum+=len[v];
    len[u]=len[hv[u]]+1;
    if(hv[u]) resp=resp*len[hv[u]]%mod*inv[sum]%mod;
}
void brf(int u){
    // cout<<"brf"<<u<<endl;
    if(u==n+1){
        resp=1ll;
        chk(1,0);
        // For(i,1,n) cout<<len[i]<<' ';cout<<endl;
        ll cnt=0;
        For(i,1,n){
            int x=i;
            while(pa[x]){
                if(!tag[x]) cnt++;
                x=pa[x];
            }
        }
        qadd(ress,resp*cnt%mod);
        return;
    }

    bool son=false;
    for(int v:ve[u]){
        if(v==pa[u]) continue;
        son=true;
        // cout<<u<<' '<<v<<endl;
        hv[u]=v,tag[v]=true,brf(u+1),tag[v]=false;
    }
    if(!son) hv[u]=0,brf(u+1);
}


void solve0()
{
    scanf("%d",&n);
    For(i,2,n){
        int x,y;scanf("%d%d",&x,&y);
        ve[x].push_back(y); ve[y].push_back(x);
    }
    ress=0;
    init(1,0);
    brf(1);
    printf("%lld\n",ress);
}
void clear0(){
    For(i,1,n) ve[i].clear();
}

int sz[maxn];
ll res[maxn];
vector<int> hm[maxn];

int son[maxn],tot;
int pre[maxn],suf[maxn];
ll f[maxn][maxn],g[maxn][maxn],h[maxn][maxn],tmp[maxn];

void dfs(int u,int fa)
{
    sz[u]=1;
    if((int)ve[u].size()==1 && fa){
        hm[u].push_back(1);
        f[u][1]=1; return;
    }

    for(int v:ve[u]) if(v^fa)
    {
        dfs(v,u),sz[u]+=sz[v];
        for(int x:hm[v]) hm[u].push_back(x+1);
    }
    sort(hm[u].begin(),hm[u].end());
    hm[u].resize(unique(hm[u].begin(),hm[u].end())-hm[u].begin());

    tot=0;
    for(int v:ve[u]) if(v^fa) son[++tot]=v;
    
    g[0][0]=1ll,pre[0]=0;
    For(i,1,tot)
    {
        int v=son[i];
        pre[i]=pre[i-1]+hm[v].back();

        For(j,0,pre[i]) g[i][j]=0;
        for(int x:hm[v])
            For(j,x,pre[i])
                if(j-x<=pre[i-1])
                    qadd(g[i][j],g[i-1][j-x]*f[v][x]%mod);
    }
    h[tot+1][0]=1ll,suf[tot+1]=0;
    Rof(i,tot,1)
    {
        int v=son[i];
        suf[i]=suf[i+1]+hm[v].back();
        For(j,0,suf[i]) h[i][j]=0;
        for(int x:hm[v])
            For(j,x,suf[i])
                if(j-x<=suf[i+1])
                    qadd(h[i][j],h[i+1][j-x]*f[v][x]%mod);
    }

    // if(u==1){
    //     cout<<tot<<endl;
    //     cout<<pre[0]<<' '<<suf[2]<<endl;
    // }

// ll sum=0;
    For(i,1,tot)
    {
        int v=son[i];
        For(j,0,pre[i-1]+suf[i+1]) tmp[j]=0;
        For(j,0,pre[i-1])
            For(k,0,suf[i+1])
                qadd(tmp[j+k],g[i-1][j]*h[i+1][k]%mod);

        // if(v==5){
            // assert(tmp[2]==499122177 && tmp[3]==499122177);
        // }

        for(int x:hm[v]){
            For(sz,x,x+pre[i-1]+suf[i+1]){
                ll pro=f[v][x]*tmp[sz-x]%mod*x%mod*inv[sz]%mod;
                qadd(res[v],pro);
                qadd(f[u][x+1],pro);
                // qadd(sum,pro);
            }
        }
    }
    // assert(sum==1);
}

void solve()
{
    scanf("%d",&n);
    For(i,2,n){
        int x,y;scanf("%d%d",&x,&y);
        ve[x].push_back(y); ve[y].push_back(x);
    }
    if(n==1){ printf("0\n"); return; }

    dfs(1,0);

    // For(i,1,n){
    //     For(j,1,n){
    //         cout<<f[i][j]<<' ';
    //     }cout<<endl;
    // }
    // For(i,1,n) cout<<res[i]<<' ';cout<<endl;

    ll ans=0;
    For(i,2,n){
        ll p=(mod+1-res[i])%mod;
        qadd(ans,p*sz[i]%mod);
    }
    printf("%lld\n",ans);
}
void clear(){
    memset(f,0,sizeof(f));
    For(i,1,n) ve[i].clear(),hm[i].clear(),res[i]=0;
}

signed main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T; scanf("%d%d",&c,&T);
    
    inv[0]=1ll; For(i,1,5000) inv[i]=getinv(i);

    c=3;

    // double st=clock();
    

    if(c<=2){
        while(T--) solve0(),clear0();
    }
    else{
        while(T--) solve(),clear();
    }
    // cout<<inv[24]<<endl;

    // double ed=clock();
    // double t=(ed-st)/CLOCKS_PER_SEC;
    // printf("%.3lf\n",t);
    return 0;
}