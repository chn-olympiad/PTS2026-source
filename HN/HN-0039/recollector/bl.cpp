#include <bits/stdc++.h>
using namespace std;
#define int long long 
const int mod=998244353;
int c,T,n;
vector<int>v[5010],t[5010];
int qp(int a,int b){
    int ans=1;
    while(b){
        if(b&1)ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
void gt(int sx,int f){
    for(auto y:t[sx]){
        if(y==f)continue;
        v[sx].push_back(y);
        gt(y,sx);
    }
}
int len[30],gl,ans,sum;int ok[30];

void df(int sx,int f,int gs){
    sum+=gs;
    if(v[sx].size()==0){
        len[sx]=1;
        return ;
    }
    int s=0;
    for(auto y:v[sx]){
        df(y,sx,gs+(y!=v[sx][ok[sx]]));
        s+=len[y];
    }
    gl=gl*len[v[sx][ok[sx]]]%mod*qp(s,mod-2)%mod;
    len[sx]=len[v[sx][ok[sx]]]+1;
}
int f[30];
void dfs(int sx){
    if(sx==n+1){
        gl=1,sum=0;
        df(1,0,0);
        for(int x=1;x<=n;x++){
            if(v[x].size()){
                (f[v[x][ok[x]]]+=gl)%=mod;
            }
        }
        ans=(ans+gl*sum)%mod;
        //cout<<sx<<' '<<gl<<' '<<sum<<'\n';
        return ;
    }
    if(v[sx].size()==0)dfs(sx+1);
    for(int x=0;x<v[sx].size();x++){
        ok[sx]=x;
        dfs(sx+1);
    }
}
signed main(){
    freopen("recollector2.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--){
        cin>>n;
        for(int x=0;x<=n;x++)v[x].clear(),t[x].clear(),ok[x]=0;
        for(int x=1;x<n;x++){
            int u,w;
            cin>>u>>w;
            t[u].push_back(w);
            t[w].push_back(u);
        }
        ans=0;
        gt(1,0);
        dfs(1);
        //cout<<ans<<'\n';
        for(int x=1;x<=n;x++){
            cout<<x<<' '<<f[x]<<'\n';
        }
        return 0;
    }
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