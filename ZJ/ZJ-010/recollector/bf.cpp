#include<bits/stdc++.h>
#define pb push_back
#define pii pair<int,int>
#define mkp make_pair
using namespace std;
const int maxn=5005,Mod=998244353;
int inv[maxn];
void reduce(int &x){if(x>=Mod) x-=Mod;}
int N,F[maxn][maxn],ans[maxn],Son[maxn];
vector<int> E[maxn];
int G[maxn],tmp[maxn],Dn[maxn];
int H[maxn][maxn],P[maxn];
int qpow(int x,int y){
    int ret=1;
    for(;y;y>>=1,x=1ull*x*x%Mod) if(y&1) ret=1ull*ret*x%Mod;
    return ret;
}
void dfs1(int x,int fa){
    Dn[x]=1;Son[x]=0;
    for(int v:E[x]) if(v!=fa) {
        dfs1(v,x);
        if(Dn[v]+1>Dn[x]) Dn[x]=Dn[v]+1,Son[x]=v;
    }
}
void dfs(int x,int fa){
    for(int v:E[x]) if(v!=fa) dfs(v,x);
    if(!Son[x]){
        F[x][1]=1;
        return;
    }
    int sum=Dn[Son[x]],lst=Son[x];
    for(int i=1;i<=Dn[Son[x]];i++) H[Son[x]][i]=F[Son[x]][i];
    for(int v:E[x]) if(v!=fa&&v!=Son[x]){
        for(int i=1;i<=sum;i++)
        for(int j=1;j<=Dn[v];j++)
         H[v][i+j]=(H[v][i+j]+1ull*H[lst][i]*F[v][j])%Mod;
        sum+=Dn[v];lst=v;
    }
    // printf("x = %d:===\n",x);
    for(int i=1;i<=Dn[Son[x]];i++){
        lst=Son[x],sum=Dn[Son[x]];G[i]=F[Son[x]][i];
        for(int v:E[x]) if(v!=fa&&v!=Son[x]){
            for(int j=1;j<=sum;j++)
            for(int k=1;k<=Dn[v];k++)
             tmp[j+k]=(tmp[j+k]+1ull*G[j]*F[v][k])%Mod;
            if(Dn[v]>=i){
                for(int j=1;j<=sum;j++){
                    tmp[i+j]=(tmp[i+j]+1ull*H[lst][j]*F[v][i])%Mod;
                }
            }
            lst=v;sum+=Dn[v];
            for(int j=1;j<=sum;j++) G[j]=tmp[j],tmp[j]=0;
        }
        // for(int j=1;j<=sum;j++) printf("%d ",G[j]);puts("");
        for(int j=1;j<=sum;j++) F[x][i+1]=(F[x][i+1]+1ull*G[j]*i%Mod*inv[j])%Mod,G[j]=0;
    }
    // for(int i=1;i<=Dn[x];i++) printf("%d ",F[x][i]);puts("");
    for(int v:E[x]) if(v!=fa){
        for(int i=1;i<=sum;i++) G[i]=H[lst][i],P[i]=0;
        int iv=qpow(F[v][Dn[v]],Mod-2);
        for(int i=sum-Dn[v];i>=1;i--){
            int t=1ull*G[i+Dn[v]]*iv%Mod;
            P[i]=t;
            for(int j=1;j<=Dn[v];j++) G[i+j]=(G[i+j]+1ull*(Mod-t)*F[v][j])%Mod;
        }
        for(int i=1;i<=Dn[v];i++)
        for(int j=1;j<=sum-Dn[v];j++)
         ans[v]=(ans[v]+1ull*F[v][i]*P[j]%Mod*j%Mod*inv[i+j])%Mod;
    }
    for(int i=1;i<=sum;i++) G[i]=0;
}
void dfs2(int x,int fa){
    for(int v:E[x]) if(v!=fa) reduce(ans[v]+=ans[x]),dfs2(v,x);
}
void solve(){
    cin>>N;
    for(int i=1;i<=N;i++) E[i].clear(),ans[i]=0;
    for(int i=1;i<=N;i++) memset(F[i],0,sizeof(int)*(N+1)),memset(H[i],0,sizeof(int)*(N+1));
    for(int i=1,x,y;i<N;i++) cin>>x>>y,E[x].pb(y),E[y].pb(x);
    dfs1(1,0);
    dfs(1,0);
    dfs2(1,0);
    int sum=0;
    for(int i=1;i<=N;i++) reduce(sum+=ans[i]);
    cout<<sum<<'\n';
}
int main(){
    cin.tie(0)->sync_with_stdio(0);
    inv[1]=1;for(int i=2;i<=5000;i++) inv[i]=Mod-1ull*inv[Mod%i]*(Mod/i)%Mod;
    int T;cin>>T>>T;while(T--) solve();
    return 0;
}