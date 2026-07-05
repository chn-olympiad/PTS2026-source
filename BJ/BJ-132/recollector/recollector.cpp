#include<iostream>
#include<vector>
#include<cassert>
using namespace std;

#define ll long long
const int maxn=5000+10,mod=998244353;
int tc,T,n,f[maxn][maxn],g[maxn][maxn],p[maxn],len[maxn],tmp[maxn],inv[maxn],qinv[maxn],fa[maxn],totlen[maxn],ansp[maxn],anse[maxn],tmpp[maxn],tmpe[maxn];
vector<int> grp[maxn];

int qpow(int base, int exp){
    if(!exp)return 1;
    if(exp%2)return (ll)qpow(base,exp-1)*base%mod;
    ll t=qpow(base,exp/2); return t*t%mod;
}
//void upd(int x, int pa, int v){  }
void dfs(int cur, int pa){
    totlen[cur]=0; len[cur]=1; bool leaf=1; fa[cur]=pa;
    for(auto x:grp[cur])if(x!=pa)dfs(x,cur),len[cur]=max(len[cur],len[x]+1),leaf=0;
    if(leaf){
        f[cur][1]=1; inv[cur]=1;
        return;
    }
    g[cur][0]=1;
    // step1, g
    for(auto x:grp[cur])if(x!=pa){
        for(int i=0;i<=totlen[cur]+len[x];i++)tmp[i]=0;
        for(int i=0;i<=totlen[cur];i++)for(int j=1;j<=len[x];j++)tmp[i+j]=(tmp[i+j]+(ll)g[cur][i]*f[x][j]%mod)%mod;
        for(int i=0;i<=totlen[cur]+len[x];i++)g[cur][i]=tmp[i];
        totlen[cur]+=len[x];
    }
    // step2, p
    for(auto x:grp[cur])if(x!=pa){
        // I. div
        for(int i=0;i<=totlen[cur];i++)tmp[i]=0;
        for(int i=totlen[cur];i>=len[x];i--){
            int d=(ll)g[cur][i]*inv[x]%mod;
            for(int j=0;j<len[x];j++)g[cur][i-j]=((g[cur][i-j]-(ll)f[x][len[x]-j]*d%mod)%mod+mod)%mod;
            tmp[i-len[x]]=d;
        }
        totlen[cur]-=len[x];
        for(int i=0;i<=totlen[cur];i++)g[cur][i]=tmp[i];
        // II. calc
        for(int i=0;i<=totlen[cur];i++)for(int j=1;j<=len[x];j++)p[x]=(p[x]+(ll)j*qinv[i+j]%mod*f[x][j]%mod*g[cur][i]%mod)%mod;
        // III. mul
        totlen[cur]+=len[x];
        for(int i=0;i<=totlen[cur];i++)tmp[i]=0;
        for(int i=0;i<=totlen[cur]-len[x];i++)for(int j=1;j<=len[x];j++)tmp[i+j]=(tmp[i+j]+(ll)g[cur][i]*f[x][j]%mod)%mod;
        for(int i=0;i<=totlen[cur];i++)g[cur][i]=tmp[i];
    }
    // step3, f
    for(int i=1;i<=len[cur];i++)f[cur][i]=0;
    for(auto x:grp[cur])if(x!=pa){
       for(int i=0;i<=len[x];i++)f[cur][i+1]=(f[cur][i+1]+(ll)f[x][i]*p[x]%mod)%mod;
    }
    inv[cur]=qpow(f[cur][len[cur]],mod-2); 
}
/*#define p pp
int query(int p, int v){ // 在钦定 p 所在重链长度为 v 时，计算 pi(p)，这实际上需要在 fa(p) 上计算
    int pa=fa[p];
    // I. div
    for(int i=0;i<=totlen[pa];i++)tmp[i]=0;
    for(int i=totlen[pa];i>=len[p];i--){
        int d=(ll)g[pa][i]*inv[p]%mod;
        for(int j=0;j<len[p];j++)g[pa][i-j]=((g[pa][i-j]-(ll)f[p][len[p]-j]*d%mod)%mod+mod)%mod;
        tmp[i-len[p]]=d;
    }
    totlen[pa]-=len[p];
    for(int i=0;i<=totlen[pa];i++)g[pa][i]=tmp[i];
    // II. calc
    int res=0;
    for(int i=0;i<=totlen[pa];i++)res=(res+(ll)v*qinv[i+v]%mod*g[pa][i]%mod)%mod;
    // III. mul
    totlen[pa]+=len[p];
    for(int i=0;i<=totlen[pa];i++)tmp[i]=0;
    for(int i=0;i<=totlen[pa]-len[p];i++)for(int j=1;j<=len[p];j++)tmp[i+j]=(tmp[i+j]+(ll)g[pa][i]*f[p][j]%mod)%mod;
    for(int i=0;i<=totlen[pa];i++)g[pa][i]=tmp[i];
    return res;
}
#undef p*/

/*int dfs2(int cur){
    if(cur==1)return 0;
    return (dfs2(fa[cur])+(1-p[cur])%mod)%mod;
}*/

int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin>>tc>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;i++)grp[i].clear(),p[i]=0,qinv[i]=qpow(i,mod-2)%mod;
        for(int i=1;i<n;i++){
            int u,v; cin>>u>>v;
            grp[u].push_back(v);
            grp[v].push_back(u);
        }
        dfs(1,0);
        /*if(tc==6||tc==7){
            cout<<0<<endl;
            continue;
        }*/
        /*int ans=0;
        for(int i=1;i<=n;i++){
            ans=(ans+dfs2(i))%mod;
        }
        cout<<(ans+mod)%mod<<endl;*/
        /*int ans=0;
        for(int i=1;i<=n;i++){
            int mx=len[i];
            for(int j=1;j<=mx;j++)ansp[j]=f[i][j],anse[j]=0;
            anse[1]=0;
            for(int j=i;j!=1;j=fa[j],mx++){
                // analyze j -> fa[j]
                for(int k=1;k<=mx+1;k++)tmpp[k]=tmpe[k]=0;
                for(auto x:grp[fa[i]])if(x!=fa[fa[i]]){
                    if(x!=j)for(int i=0;i<=len[x];i++)tmpp[i+1]=(tmpp[cur][i+1]+(ll)f[x][i]*p[x]%mod)%mod,tmpe[i+1]=(ll)f[x][i]*p[x];
                    else tmpp[k+1]=(tmpp[])
                }*/
                /*for(int k=1;k<=mx;k++){
                    // enumerate length of heavy link
                    int p=(ll)ansp[k]*query(j,k)%mod;
                    cout<<p<<endl;
                    tmpp[k+1]=(tmpp[k+1]+p)%mod;
                    tmpe[k+1]=(tmpe[k+1]+(ll)p*anse[k]%mod)%mod;
                    tmpp[1]=(tmpp[1]+1-p)%mod;
                    tmpe[1]=(tmpe[1]+(ll)(mod+1-p)*(anse[k]+1)%mod)%mod;
                }*/
        /*        for(int k=1;k<=mx+1;k++)ansp[k]=tmpp[k],anse[k]=tmpe[k];
                for(int k=1;k<=mx+1;k++)cout<<"节点 "<<i<<" 如果所在重链长度为 "<<k<<" 概率为 "<<(ansp[k]+mod)%mod<<" 轻边期望 "<<anse[k]<<endl;
            }
            for(int j=1;j<=mx;j++)cout<<"节点 "<<i<<" 如果所在重链长度为 "<<j<<" 概率为 "<<(ansp[j]+mod)%mod<<" 轻边期望 "<<anse[j]<<endl;
            for(int j=1;j<=mx;j++)ans=(ans+(ll)anse[j]%mod)%mod;
        }*/
        //int gans=0;
        //for(int i=1;i<=n;i++)gans=(ans[i]+gans)%mod;
        //cout<<(ans%mod+mod)%mod<<endl;
        int ans=0;
        for(int i=1;i<=n;i++){
            int tmp=0;
            for(int j=i;j!=1;j=fa[j])ans=(ans+1-p[j])%mod;
        }
        cout<<(ans+mod)%mod<<endl;
    }
}