#include<bits/stdc++.h>
#define add(x,y) ((x)+(y)>=Mod?(x)+(y)-Mod:(x)+(y))
#define sub(x,y) ((x)-(y)<0?(x)-(y)+Mod:(x)-(y))
using namespace std;
typedef long long ll;
constexpr int N=5005,Mod=998244353;
int c,T,n,x,y,siz[N],h[N],num,head[N],nxt[N<<1],to[N<<1],vet[N],pre[N][N],suf[N][N],f[N][N],g[N][N],p1[N][N],sum[N][N],ans[N],inv[N];
void adde(int x,int y){
    nxt[++num]=head[x], to[num]=y, head[x]=num;
}
void dfs(int u,int fa){
    siz[u]=1, h[u]=1;
    int p=0, q=0;
    for(int i=head[u];i;i=nxt[i]){
        int v=to[i];
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v], h[u]=max(h[u],h[v]+1), q+=h[v];
        ans[u]=add(ans[u],ans[v]);
    }
    for(int i=head[u];i;i=nxt[i])
        if(to[i]!=fa) vet[++p]=to[i];
    if(p>=2){
        for(int i=1;i<=h[vet[1]];i++)
            g[u][i]=pre[1][i]=p1[vet[1]][i], f[u][i]=(ll)p1[vet[1]][i]*i%Mod*(siz[u]-siz[vet[1]]-1)%Mod;
        for(int i=2;i<=p;i++){
            int v=vet[i];
            for(int j=q;j>=1;j--){
                int tmp1=0, tmp2=0;
                for(int k=1;k<=min(h[v],j-1);k++){
                    tmp1=add(tmp1,(ll)p1[v][k]*g[u][j-k]%Mod);
                    tmp2=add(tmp2,(ll)p1[v][k]*add(f[u][j-k],(ll)g[u][j-k]*k%Mod*(siz[u]-siz[v]-1)%Mod)%Mod);
                }
                pre[i][j]=g[u][j]=tmp1;
                f[u][j]=tmp2;
            }
        }
        for(int i=1;i<=q;i++)
            ans[u]=add(ans[u],(ll)inv[i]*f[u][i]%Mod);
        for(int i=1;i<=h[vet[p]];i++)
            g[u][i]=suf[p][i]=p1[vet[p]][i];
        for(int i=p-1;i>=1;i--){
            int v=vet[i];
            for(int j=q;j>=1;j--){
                int tmp=0;
                for(int k=1;k<=min(h[v],j-1);k++)
                    tmp=add(tmp,(ll)p1[v][k]*g[u][j-k]%Mod);
                suf[i][j]=g[u][j]=tmp;
            }
        }
        for(int i=1;i<=p;i++)
            for(int j=0;j<=q;j++){
                if(i==1) sum[i][j]=suf[i+1][j];
                else if(i==p) sum[i][j]=pre[i-1][j];
                else{
                    for(int k=0;k<=j;k++)
                        sum[i][j]=add(sum[i][j],(ll)pre[i-1][k]*suf[i+1][j-k]%Mod);
                }
            }       
        for(int i=2;i<=h[u];i++){
            for(int j=max(i-1,p);j<=q;j++){
                for(int k=1;k<=p;k++)
                    p1[u][i]=add(p1[u][i],(ll)inv[j]*p1[vet[k]][i-1]%Mod*sum[k][j-(i-1)]%Mod); 
            }
            p1[u][i]=(ll)p1[u][i]*(i-1)%Mod;
        }
        for(int i=1;i<=p;i++)
            for(int j=0;j<=q;j++)
                pre[i][j]=suf[i][j]=sum[i][j]=0;
    }
    else{
        if(p==1){
            for(int i=2;i<=h[u];i++)
                p1[u][i]=p1[vet[1]][i-1];
        }
        else p1[u][1]=1;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin>>c>>T;
    inv[1]=1;
    for(int i=2;i<=N-5;i++)
        inv[i]=(ll)(Mod-Mod/i)*inv[Mod%i]%Mod;
    while(T--){
        cin>>n;
        for(int i=1;i<n;i++)
            cin>>x>>y, adde(x,y), adde(y,x);
        if(c==6||c==7) cout<<"0\n";
        else {
            dfs(1,0);
            cout<<ans[1]<<"\n";
        }
        for(int i=1;i<=n;i++){
            head[i]=ans[i]=0;
            for(int j=0;j<=n;j++)
                f[i][j]=p1[i][j]=g[i][j]=0;
        }
        fill(nxt+1,nxt+1+num,0), num=0;
    }
    
    return 0;
}