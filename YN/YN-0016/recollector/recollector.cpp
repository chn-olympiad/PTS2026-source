#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
typedef long long LL;
const int N=5000+10;
const int Mod=998244353;
namespace problem{
bool BEgin;
int n,k;
std::vector<int> G[N];
int siz[N],dep[N],fr[N],nx[N];
LL f[N][N];
LL pr[N][N],sf[N][N];
LL g[N],ny[5005],as[N];
LL ans=0;
LL qqp(LL a,LL b){
    LL rs=1;
    while(b){
        if(b&1)rs=(rs*a)%Mod;
        a=(a*a)%Mod;
        b>>=1;
    }
    return rs;
}
void dfs1(int u,int ff){
    dep[u]=siz[u]=1;
    int lst=0;
    for(int v:G[u]){
        if(v==ff)continue;
        dfs1(v,u);
        fr[v]=lst;
        nx[lst]=v;
        lst=v;
        siz[u]+=siz[v];
        dep[u]=std::max(dep[u],dep[v]+1);
    }
}
void dp(int u,int ff){
    //std::cout<<u<<" "<<dep[u]<<" "<<siz[u]<<"base\n";
    if(ff!=0 && G[u].size()==1){
        f[u][1]=1;
        return ;
    }
    for(int v:G[u]){
        if(v==ff)continue;
        dp(v,u);
    }
    for(int v:G[u]){
        if(v==ff)continue;
        for(int i=siz[u];i>=0;i--){
            for(int j=1;j<=dep[v];j++){
                if(i-j>=0)pr[v][i]=(pr[v][i]+pr[fr[v]][i-j]*f[v][j])%Mod;
            }
            //std::cout<<v<<" "<<i<<" "<<pr[v][i]<<" "<<dep[v]<<" "<<f[v][1]<<"sf\n";
        }
    }
    for(auto it=G[u].rbegin();it!=G[u].rend();it++){
        int v=(*it);
        if(v==ff)continue;
        for(int i=siz[u];i>=0;i--){
            for(int j=1;j<=dep[v];j++){
                if(i-j>=0)sf[v][i]=(sf[v][i]+sf[nx[v]][i-j]*f[v][j])%Mod;
            }
            //std::cout<<sf[v][i]<<" ";
        }
    }
    for(int v:G[u]){
        if(v==ff)continue;
        for(int i=0;i<=siz[u];i++){
            g[i]=0;
            for(int j=0;j<=i;j++){
                g[i]=(g[i]+pr[fr[v]][j]*sf[nx[v]][i-j])%Mod;
            }
            //std::cout<<v<<" "<<g[i]<<"g\n";
        }
        for(int l=1;l<=dep[v];l++){
            for(int m=l;m<=siz[u];m++){
                LL tmp=f[v][l]*g[m-l]%Mod*l%Mod*ny[m]%Mod;
                f[u][l+1]=(f[u][l+1]+tmp)%Mod;
                as[v]=(as[v]+tmp)%Mod;
            }
        }
        ans=(ans+(1-as[v]+Mod)*siz[v])%Mod;
    }
    //for(int i=1;i<=dep[u];i++)std::cout<<u<<" "<<i<<" "<<f[u][i]<<"f\n";
}
bool ENd;
void solve(){
    std::cerr<<(&ENd-&BEgin)/1024/1024<<"\n";
    for(int i=0;i<=5000;i++){
        ny[i]=qqp(i,Mod-2);
    }
    int C,T;
    std::cin>>C>>T;
    while(T--){
        std::cin>>n;
        for(int i=1;i<=n;i++)G[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            std::cin>>u>>v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        ans=0;
        for(int i=0;i<=n;i++){
            for(int j=0;j<=n;j++){
                f[i][j]=pr[i][j]=sf[i][j]=0;
            }
            siz[i]=dep[i]=fr[i]=nx[i]=g[i]=as[i]=0;
        }
        dfs1(1,0);
        f[0][0]=1;
        sf[0][0]=pr[0][0]=1;
        dp(1,0);
        std::cout<<ans<<"\n";
    }
}
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    std::ios::sync_with_stdio(0);
    std::cout.tie(0);
    std::cin.tie(0);

    problem::solve();
    return 0;
}
