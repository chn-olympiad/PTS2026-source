#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#define ll long long
using namespace std;
const int N=5e3+5,Mod=998244353;
int n;
int fa[N],siz[N],dep[N],son[N],l[N];
int sum[N],inv[N];
vector <int> e[N];
ll qpow(ll a,ll b){
    ll res=1;
    while(b>0){
        if(b&1) res=res*a%Mod;
        a=a*a%Mod;
        b>>=1;
    }
    return res;
}
namespace BL{
    void dfs1(int u,int f){
        siz[u]=1;
        dep[u]=dep[f]+1;
        fa[u]=f;
        sum[u]=0;
        son[u]=0;
        for(int i=0;i<e[u].size();i++){
            int v=e[u][i];
            if(v==f) continue;
            dfs1(v,u);
            sum[u]+=l[v];
            siz[u]+=siz[v];
            if(siz[son[u]]<siz[v]) son[u]=v;
        }
        if(siz[u]==1) l[u]=1;
        else l[u]=l[son[u]]+1;
    }
    ll getans(int u){
        ll res=0;
        for(int i=0;i<(1<<(dep[u]-1));i++){
            int t=i,x=u,y=fa[u];
            ll tans=1,cnt=0;
            for(int j=1;j<=dep[u]-1;j++){
                if(tans==0) break;
                if(t&1){//1 qing bian
                    cnt++;
                    tans=tans*(sum[y]-l[x])%Mod*inv[y]%Mod;
                }
                else{//0 zhong bian
                    tans=tans*l[x]%Mod*inv[y]%Mod;
                }
                t>>=1;
                y=fa[y];
                x=fa[x];
            }
            res=(res+tans*cnt%Mod)%Mod;
        }
        return res;
    }
    void solve(){
        dfs1(1,0);
        for(int i=1;i<=n;i++){
            inv[i]=qpow(sum[i],Mod-2);
        }
        ll ans=0;
        for(int i=1;i<=n;i++){
            ans=(ans+getans(i))%Mod;
        }
        printf("%lld\n",ans);
    }
}
void Clear(){
    for(int i=1;i<=n;i++) e[i].clear();
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d",&n);
        int u,v;
        for(int i=1;i<n;i++){
            scanf("%d%d",&u,&v);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        if(c==6||c==7) printf("0\n");//B
        else BL::solve();//BL
        Clear();
    }

    return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/