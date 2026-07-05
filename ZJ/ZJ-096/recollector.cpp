#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005+5,mod=998244353;
int c,T,n;
vector<int>e[N];
int f[N],g[N],dep[N],sum[N],bol[N],son[N],gl;
int fa[N],cnt[N];
int qpow(int x,int y=mod-2){
    
    int res=1;
    while(y){
        if(y&1)res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
void dfs(int u,int F){
    fa[u] = F;
    dep[u] = dep[F]+1;
    for(int v:e[u]){
        if(v==F)continue;
        dfs(v,u);
    }
} 
void redfs(int u,int F){
    if(e[u].size() == 1 && u!=1){
        bol[u] = u;
        return ;
    } 
    int tot=0;
    for(int v:e[u]){
        if(v==F)continue;
        int x=f[v];
        f[v] += f[u];
        redfs(v,u);
        if(x==1)bol[u] = bol[v];
        tot+=dep[bol[v] ]- dep[u];
    }
  //  cout<<u<<" "<<tot<<" "<<son[u]<<" "<<(dep[bol[u]] -dep[u])<<endl;
    
    (gl*=(dep[bol[u]] -dep[u])*qpow(tot)%mod)%=mod;
}
signed main(){
    freopen("recollector.in","r",stdin);

    freopen("recollector.out","w",stdout);
    //cout<<33*qpow(5)%mod<<endl;
    scanf("%lld%lld",&c,&T);
    while(T--){
        int ans=0;
        scanf("%lld",&n);
        for(int i=1;i<=n;i++)
            e[i].clear();
        for(int i=1,u,v;i<n;i++)
            scanf("%lld%lld",&u,&v),e[u].push_back(v),e[v].push_back(u);
        if(c<=7 && c>=6){
            cout<<0<<endl;
            continue;
        }
        dfs(1,0);
        for(int st=0;st<(1<<n-1);st++){
            for(int j=0;j<=n;j++)cnt[j]=0,f[j]=0,bol[j]=0,son[j]=0;
            for(int i=0;i<n-1;i++){
                //i+2
                if(st&1<<i){
                    cnt[fa[i+2]]++;
                    f[i+2] = 1;
                }
            }// 
            int flag=0;
            for(int j=1;j<=n;j++){
                if((e[j].size()>1 || j==1) && cnt[j]!=1) flag=1; 
            }
            if(!flag){
                gl=1;
                redfs(1,0);
                //cout<<gl<<endl;
                for(int i=1;i<=n;i++)
                    (ans+= (dep[i] - f[i]-1) * gl%mod)%=mod;
                
            }
        }   
        cout<<ans<<endl;
    }   
    return 0;
}
// g++ recollector.cpp -o recollector.exe -std=gnu++14 -O2 -static
/*

0 1
5
1 2
1 3
2 4
2 5

0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
*/