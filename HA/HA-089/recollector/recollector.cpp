#include<bits/stdc++.h>
#define int long long
#define N 5005
#define mod 998244353
using namespace std;
int id,Tc=1,n,inv[N],f[N][N],g1[N][N],g2[N][N],siz[N],g[N];
vector<int>e[N];
void add(int a,int b){
    e[a].push_back(b);
}
int ksm(int x,int y){
    int res=1;
    while(y){
        if(y&1)(res*=x)%=mod;
        (x*=x)%=mod;
        y>>=1;
    }
    return res;
}
void init(){
    for(int i=1;i<=5000;i++){
        inv[i]=ksm(i,mod-2);
    }
}
int res;
void dfs(int u,int fa){
    siz[u]=1;
    vector<int>son;
    son.push_back(0);
    for(auto v:e[u]){
        if(v==fa)continue;
        son.push_back(v);
        dfs(v,u);
        siz[u]+=siz[v];
    }
    if(son.size()==1){
        f[u][1]=1;
        return;
    }
    memset(g1[0],0,sizeof g1[0]);
    memset(g2[son.size()],0,sizeof g2[son.size()]);
    g1[0][0]=g2[son.size()][0]=1;
    int cur=1;
    for(int i=1;i<son.size();i++){
        int v=son[i];
        for(int j=0;j<=cur+siz[v];j++){
            g1[i][j]=0;
        }
        for(int j=0;j<=cur;j++){
            for(int k=1;k<=siz[v];k++){
                (g1[i][j+k]+=g1[i-1][j]*f[v][k])%=mod;
            }
        }
        cur+=siz[v];
    }
    cur=1;
    for(int i=son.size()-1;i;i--){
        int v=son[i];
        for(int j=0;j<=cur+siz[v];j++){
            g2[i][j]=0;
        }
        for(int j=0;j<=cur;j++){
            for(int k=1;k<=siz[v];k++){
                (g2[i][j+k]+=g2[i+1][j]*f[v][k])%=mod;
            }
        }
        cur+=siz[v];
    }
    // if(u==4)cerr<<g1[2][9]<<'\n';
    int s1=0,s2=siz[u]-1;
    for(int i=1;i<son.size();i++){
        int v=son[i];
        int sum=0;
        s2-=siz[v];
        memset(g,0,sizeof g);
        for(int j=0;j<=s1;j++){
            for(int k=0;k<=s2;k++){
                (g[j+k]+=g1[i-1][j]*g2[i+1][k])%=mod;
            }
        }
        for(int x=0;x<=s1+s2;x++){
            if(!g[x])continue;
            for(int j=1;j<=siz[v];j++){
                if(!f[v][j])continue;
                int tmp=g[x]*inv[x+j]%mod*j%mod*f[v][j]%mod;
                // if(u==4)cerr<<u<<' '<<v<<' '<<x<<' '<<y<<' '<<j<<' '<<g1[i-1][x]<<' '<<g2[i+1][y]<<' '<<f[v][j]<<' '<<inv[x+y+j]<<'\n';
                (sum+=tmp)%=mod;
                (f[u][j+1]+=tmp)%=mod;
            }
        }
        s1+=siz[v];
        // cerr<<sum<<' '<<v<<' '<<siz[v]<<'\n';
        (res+=(mod+1-sum)*siz[v])%=mod;
    }
    cur=1;
    for(int i=1;i<son.size();i++){
        cur+=siz[son[i]];
        for(int j=0;j<=cur;j++){
            g1[i][j]=0;
        }
    }
    cur=1;
    for(int i=son.size()-1;i;i--){
        cur+=siz[son[i]];
        for(int j=0;j<=cur;j++){
            g2[i][j]=0;
        }
    }
}
void solve(int cs){
    if(!cs)return;
    cin>>n;
    for(int i=1;i<=n;i++){
        e[i].clear();
    }
    for(int i=1;i<n;i++){
        int a,b;
        cin>>a>>b;
        add(a,b);add(b,a);
    }
    memset(f,0,sizeof f);
    memset(g1,0,sizeof g1);
    memset(g2,0,sizeof g2);
    res=0;
    dfs(1,0);
    cout<<res<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    init();
    cin>>id>>Tc;
    for(int cs=1;cs<=Tc;cs++){
        solve(cs);
    }
    // cerr<<clock()*1.0/CLOCKS_PER_SEC<<'\n';
    return 0;
}