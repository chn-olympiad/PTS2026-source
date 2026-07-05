#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int c,T;
int vis[25],Ck,lian[25],son[25],gai=1,siz[25];
vector<int> g[5055];
void dfs(int cur,int fa){
    siz[cur]=1;
    int sum=0,kk=0;
    for(int i=0;i<g[cur].size();i++){
        int v=g[cur][i];
        if(v==fa){
            continue;
        }
        kk=1;
        sum+=vis[v];
        if(vis[v])son[cur]=v;
        dfs(v,cur);
        siz[cur]+=siz[v];
    }
    if(sum!=1 && kk){
        Ck=0;
    }
    if(kk==0){
        lian[cur]=1;
    }else{
        lian[cur]=lian[son[cur]]+1;
    }
}
int kuai_mi(int x,int y){
    int ans=1;
    while(y){
        if(y&1){
            ans*=x;
            ans%=mod;
        }
        x*=x;
        x%=mod;
        y>>=1;
    }
    return ans;
}
int ans=0;
void ddfs(int cur,int fa){
    int zong=0,id=0;
    int visaa=0;
    for(int i=0;i<g[cur].size();i++){
        int v=g[cur][i];
        if(v==fa){
            continue;
        }
        visaa=1;
        if(v==son[cur]){
            id=lian[v];
        }else{
            ans+=siz[v];
            ans%=mod;
        }
        zong+=lian[v];
        ddfs(v,cur);
    }
    if(visaa){
        gai=gai*kuai_mi(zong,mod-2)%mod*id%mod;
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--){
        int n;
        cin>>n;
        if(c<=5){
            for(int i=1;i<=n;i++){
                g[i].clear();
            }
            for(int i=1;i<n;i++){
                int u,v;
                cin>>u>>v;
                g[u].push_back(v);
                g[v].push_back(u);
            }
            int daan=0;
            for(int i=0;i<(1<<n);i++){
                memset(vis,0,sizeof(vis));
                for(int j=1;j<=n;j++){
                    if((1<<j-1)&i){
                        vis[j]=1;
                    }
                }
                Ck=1;
                dfs(1,0);
                if(Ck){
                    if(i&1){
                        continue;
                    }
                    gai=1;
                    ans=0;
                    ddfs(1,0);
                    daan+=ans*gai%mod;
                    daan%=mod;
                }
            }
            cout<<daan<<'\n';
        }else{
            cout<<0<<'\n';
        }
        
    }
    return 0;
}