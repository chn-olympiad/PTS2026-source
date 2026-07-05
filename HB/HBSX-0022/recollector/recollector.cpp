#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int c,t,n,f[5005][5005],sz[5005],ff[2][5005],ans;
vector<int> e[5005];
set<int> g[5005],gg[2];
int power(int x,int y){
    int res=1;
    while(y){
        if(y&1)res=res*x%mod;
        y>>=1;
        x=x*x%mod;
    }
    return res;
}
void dfs(int x,int fa){
    g[x].clear();
    for(int i=1;i<=n;i++)f[x][i]=0;
    sz[x]=1;
    for(auto i:e[x])if(i!=fa){
        dfs(i,x);
        sz[x]+=sz[i];
    }
    if(sz[x]==1){
        g[x].insert(1);
        f[x][1]=1;
        return;
    }
    for(auto i:e[x])if(i!=fa){
        int id=0;
        gg[0].insert(0);
        ff[0][0]=1;
        for(auto j:e[x])if(j!=fa&&j!=i){
            id^=1;
            for(auto r:gg[id^1]){
                for(auto l:g[j]){
                    ff[id][l+r]=(ff[id][l+r]+ff[id^1][r]*f[j][l])%mod;
                    gg[id].insert(l+r);
                }
                ff[id^1][r]=0;
            }
            gg[id^1].clear();
        }
        for(auto j:gg[id]){
            for(auto l:g[i]){
                int tmp=ff[id][j]*f[i][l]%mod*power(l+j,mod-2)%mod*l%mod;
                ans=(ans+(sz[x]-sz[i]-1)*tmp)%mod;
                g[x].insert(l+1);
                f[x][l+1]=(f[x][l+1]+tmp)%mod;
            }
            ff[id][j]=0;
        }
        gg[id].clear();
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++)e[i].clear();
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        ans=0;
        dfs(1,1);
        cout<<ans<<endl;
    }
    return 0;
}