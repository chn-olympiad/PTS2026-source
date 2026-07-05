
#include<bits/stdc++.h>
// #define int long long
#define mod 998244353
using namespace std;
inline int pls(const int &x,const int &y){return x+y>=mod?x+y-mod:x+y;}
inline int add(int &x,const int &y){return x=pls(x,y);}
inline int sub(int &x,const int &y){return x=pls(x,mod-y);}

int fpow(const int &a,const int &b){
    if (!b) return 1;
    int t=fpow(a,b>>1);
    if (b&1) return 1ll*t*t%mod*a%mod;
    return 1ll*t*t%mod;
}

int Iv[5005];
void Init(){
    for (int i=1;i<=5000;i++) Iv[i]=fpow(i,mod-2);
    return ;
}

int n;
vector<int> ed[5005];

int f[5005][5005];
int sf[5005][5005];
int g[5005][2][5005];


int mx[5005], sz[5005], fa[5005];
void get_s(const int &u){
    for (int i=1;i<=mx[u];i++)
        sf[u][i]=pls(sf[u][i-1],f[u][i]);
    return ;
}

int tmp[5005];
int ans[5005];
int aans;
void dfs(int u,int fat){
    mx[u]=1; sz[u]=1; fa[u]=fat;
    memset(f[u],0,sizeof(f[u]));
    int flag=0; 
    memset(g[u],0,sizeof(g[u]));
    g[u][flag][0]=1;
    for (auto v:ed[u]){
        if (v==fat) continue;
        dfs(v,u); mx[u]=max(mx[u],mx[v]+1);

        for (int i=0;i<=sz[u];i++){
            for (int j=1;j<=mx[v];j++)
            add(g[u][flag^1][i+j],1ll*g[u][flag][i]*f[v][j]%mod);
            g[u][flag][i]=0;
        }
        flag^=1;
        sz[u]+=sz[v];
    }
    if (flag) swap(g[u][flag],g[u][flag^1]);

    flag=0;
    for (auto i:ed[u]){
        if (i==fat) continue;
        flag=1;
        int X=0, Inv;
        for (int j=1;j<=mx[i];j++){
            if (f[i][j]){
                X=j, Inv=fpow(f[i][j],mod-2);
                break;
            }
        }
        // printf("%d %d>\n",X,i);
        for (int j=0;j<=sz[u];j++) tmp[j]=g[u][0][j];
        for (int j=0;j<=sz[u]-sz[i];j++){
            tmp[j]=1ll*tmp[j+X]*Inv%mod;
            for (int k=X;k<=sz[i];k++)
                sub(tmp[j+k],1ll*tmp[j]*f[i][k]%mod);
            for (int k=X;k<=sz[i];k++)
                add(ans[i],1ll*Iv[j+k]*tmp[j]%mod*f[i][k]%mod*j%mod);
            for (int k=X;k<=sz[i];k++){
                add(f[u][k+1],1ll*Iv[j+k]*tmp[j]%mod*f[i][k]%mod*k%mod);
                // if (u==1&&j==2&&k==3) printf(">>>> %d %d %d %d <<<<\n",Iv[j+k],tmp[j],f[i][k],k);
            }
        }
        // printf("Err: %d,%d>\n",i,X);
        // for (int j=1;j<=sz[u]-sz[i];j++) printf("%d ",tmp[j]); puts("");
        add(aans,1ll*ans[i]*sz[i]%mod);
    }
    if (!flag) f[u][1]=1;
    return get_s(u);
}
void Solve(){
    scanf("%d",&n);
    for (int i=1;i<=n;i++) ed[i].clear();
    for (int i=1;i<n;i++){
        int u,v; scanf("%d %d",&u,&v);
        ed[u].push_back(v); ed[v].push_back(u);
    }
    memset(ans,0,sizeof(ans));
    aans=0;
    dfs(1,0);

    // for (int i=1;i<=n;i++){
    //     for (int j=1;j<=n;j++) printf("%d ",f[i][j]);
    //     puts("");
    // }

    printf("%d\n",aans);
    return ;
}

signed main(){
    // freopen("recollector.in","r",stdin);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    Init();
    int c,t; scanf("%d %d",&c,&t);
    while (t--) Solve();
    return 0;
}