#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+5,mod=998244353;
int id,T,n,ans,son[N],l[N],d[N],siz[N];
vector<int>a[N];
int frac(int x,int y){
    int s=x,b=mod-2;
    while(b){
        if(b&1) s=s*y%mod;
        y=y*y%mod,b>>=1;
    }
    return s;
}
int dfs2(int x,int fa,int dep,int &ans){
    ans+=dep;
    int i=0,s=0,k=1,pos=0;
    for(int y:a[x]){
        if(y==fa) continue ;
        i++;
        k=k*dfs2(y,x,dep+(i!=d[x]),ans)%mod;
        s+=l[y];
        pos=(i==d[x]?y:pos);
    }
    if(!s){
        l[x]=1;
        return 1;
    }
    l[x]=l[pos]+1;
    return k*frac(l[pos],s)%mod;
}
void dfs1(int x){
    if(x>n){
        int s=0;
        int k=dfs2(1,0,0,s);
        ans=(ans+s*k)%mod;
        return ;
    }
    if(!siz[x]) dfs1(x+1);
    else for(int i=1;i<=siz[x];i++) d[x]=i,dfs1(x+1);
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++){
        siz[i]=-(bool)(i-1);
        a[i].clear();
    }
    ans=0;
    for(int i=1;i<n;i++){
        int x,y;
        scanf("%lld%lld",&x,&y);
        a[x].push_back(y),siz[x]++;
        a[y].push_back(x),siz[y]++;
    }
    dfs1(1);
    cout<<ans<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>id>>T;
    while(T--) solve();
    return 0;
}