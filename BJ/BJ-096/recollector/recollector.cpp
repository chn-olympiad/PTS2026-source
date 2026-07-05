//Win@2026SX_Day1#AK!
#include<bits/stdc++.h>
using namespace std;
const int N=5050,M=998244353;
int n,t,u,v;
long long l[N],sum[N],ans,sz[N],tmp;
vector<int>tr[N];
long long qpow(long long a,int b){
    long long ans=1;
    while(b){
        if(b&1)ans=ans*a%M;
        a=a*a%M;
        b>>=1;
    }
    return ans;
}
void dfs(int x,int f){
    sz[x]=1;
    for(auto y:tr[x]){
        if(y==f)continue;
        dfs(y,x);
        sum[x]=(l[y]+sum[x])%M;
        sz[x]+=sz[y];
    }
    for(auto y:tr[x]){
        if(y==f)continue;
        tmp=qpow(sum[x],M-2)%M*l[y]%M;
        l[x]=(tmp*l[y]%M+l[x])%M;
        ans=((1-tmp+M)%M*sz[y]%M+ans)%M;
    }
    l[x]++;
    l[x]%=M;
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>t>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++){
            tr[i].clear();
            l[i]=sum[i]=sz[i]=0;
        }
        ans=0;
        for(int i=1;i<n;i++){
            cin>>u>>v;
            tr[u].push_back(v);
            tr[v].push_back(u);
        }
        dfs(1,0);
        cout<<ans<<'\n';
    }
    return 0;
}