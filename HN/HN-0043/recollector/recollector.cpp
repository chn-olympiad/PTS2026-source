#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+1,mo=998244353;
int c,t,n,u,v,fa[N],l[N],ch[N],f[N][N],ans,de[N];
vector<int> x[N];
deque<int> q;
int ksm(int s,int k){
    if(k==0) return 1;
    if(k==1) return s;
    int cnt=1;
    if(k%2==1) cnt=s;
    cnt*=ksm(s*s%mo,k/2);
    return cnt%mo;
}
void dfs(int s){
    int cnt=0;
    de[s]=de[fa[s]]+1;
    for(int i=0;i<x[s].size();i++){
        dfs(x[s][i]);
        cnt+=l[x[s][i]];
    }
    cnt=ksm(cnt,mo-2);
    l[s]=1;
    for(int i=0;i<x[s].size();i++){
        ch[x[s][i]]=l[x[s][i]]*cnt%mo;
        l[s]+=l[x[s][i]]*ch[x[s][i]]%mo;
        l[s]%=mo;
    }
}
void dp(int s){
    f[s][0]=f[fa[s]][0]*ch[s]%mo;
    for(int i=1;i<=de[s];i++){
        f[s][i]=f[fa[s]][i]*ch[s]%mo+f[fa[s]][i-1]*(1-ch[s]+mo)%mo;
        f[s][i]%=mo;
        ans+=f[s][i]*i%mo;
        ans%=mo;
    }
    for(int i=0;i<x[s].size();i++){
        dp(x[s][i]);
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<n;i++){
            cin>>u>>v;
            fa[v]=u;
            x[u].push_back(v);
        }
        dfs(1);
        ch[1]=1;
        f[0][0]=1;
        dp(1);
        cout<<ans<<'\n';
        ans=0;
        for(int i=1;i<=n;i++){
            x[i].clear();
        }
    }
    return 0;
}