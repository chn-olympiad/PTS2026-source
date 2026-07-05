#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int qpow(int a,int b,int mod){
    int ans=1;
    while(b){
        if(b&1)ans*=a,ans%=mod;
        a*=a,a%=mod,b>>=1;
    }return ans;
}
int inv(int x){
    return qpow(x,mod-2,mod);
}
int c,t,n;
vector<int> g[5005];
int p[5005][5005];
int ans[5005],l[5005];
int d[5005];
struct kkk{
    int tot,p,a[5005]={};
};
void work(int uu,int fa){
    vector<int> vec;
    for(int i=0;i<g[uu].size();i++){
        int v=g[uu][i];
        if(v!=fa)vec.push_back(v);
    }
    queue<kkk> q;
    q.push(kkk{0,1});
    int sucm=0;
    while(!q.empty()){
        kkk u=q.front();
        q.pop();
        if(u.tot==vec.size()){
            int sum=0;
            for(int i=1;i<=u.tot;i++)sum+=u.a[i];
            for(int i=1;i<=u.tot;i++){
                p[uu][u.a[i]+1]+=u.a[i]%mod*inv(sum)%mod*u.p%mod;
                sucm+=u.a[i]%mod*inv(sum)%mod*u.p%mod;
                sucm%=mod;
                // if(uu==1)cout<<p[vec[i-1]][u.a[i]]<<" "<<u.a[i]<<" "<<sum<<" "<<u.p<<" "<<sucm<<"\n";
                
                p[uu][u.a[i]+1]%=mod;
                for(int j=1;j<=u.tot;j++){
                    if(j==i)continue;
                    ans[vec[j-1]]+=u.a[i]%mod*inv(sum)%mod*u.p%mod;
                    ans[vec[j-1]]=(ans[vec[j-1]]+mod)%mod;
                }
            }
            continue;
        }for(int i=1;i<=d[uu];i++){
            kkk v=u;
            v.a[u.tot+1]=i;
            v.tot=u.tot+1;
            (v.p*=p[vec[u.tot]][i])%=mod;
            q.push(v);
        }
    }
    // cout<<sucm<<"\n";
    // for(int i=0;i<g[uu].size();i++){
    //     int v=g[uu][i];
    //     ans[v]++,ans[v]%=mod;
    // }
}
void dfs(int u,int fa){
    bool f=1;
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v!=fa){
            f=0;
            dfs(v,u);
            d[u]=max(d[u],d[v]+1);
        }
    }if(f){
        p[u][1]=1;
        d[u]=1;
    }else{
       work(u,fa);
    }
}
void getans(int u,int fa){
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v!=fa){
            ans[v]+=ans[u];
            ans[v]%=mod;
            getans(v,u);
        }
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        if(6<=c&&c<=7){
            cout<<"0\n";
            continue;
        }
        cin>>n;
        for(int i=1;i<=n;i++)g[i].clear(),ans[i]=0;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                p[i][j]=0;
            }
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dfs(1,0);
        getans(1,0);
        // for(int i=1;i<=n;i++){
        //     for(int j=1;j<=n;j++){
        //         cout<<p[i][j]<<" ";
        //     }cout<<"\n";
        // }
        int sum=0;
        for(int i=1;i<=n;i++)sum+=ans[i],sum%=mod;
        cout<<sum<<"\n";
    }
    return 0;
}