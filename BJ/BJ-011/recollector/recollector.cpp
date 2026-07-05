#include<bits/stdc++.h>
#define int long long
void read(int &x){
    x=0;char c=getchar();bool neg=0;
    for(;!isdigit(c);c=getchar())neg=(c=='-');
    for(;isdigit(c);c=getchar())x=(x<<1)+(x<<3)+(c^48);
    if(neg)x=-x;
}
#define read2(a,b) read(a),read(b)
#define read3(a,b,c) read2(a,b),read(c)
using namespace std;
constexpr int mod=998244353;
int n,sz[5005],fa[5005];
int inv[5005];
int qp(int x,int y){
    int res=1;
    while(y){
        if(y&1)res*=x,res%=mod;
        x*=x,x%=mod,y>>=1;
    }
    return res;
}
vector<int>e[5005];
void dfs(int p,int f){
    sz[p]=1;
    for(int x:e[p]){
        if(x==f)continue;
        fa[x]=p;
        dfs(x,p);
        sz[p]+=sz[x];
    }
}
bool chk(int S){
    for(int p=1;p<=n;p++){
        int cnt=0;
        if(fa[p]&&e[p].size()==1)continue;
        for(int x:e[p]){
            if(x==fa[p])continue;
            cnt+=(S>>x-2&1);
        }
        // cout<<bitset<10>(S)<<" "<<cnt<<" "<<p<<endl;
        if(cnt!=1)return 0;
    }
    return 1;
}
int len[5005];
int calc1(int S,int p){
    int res=1,sum=0;
    len[p]=1;
    if(fa[p]&&e[p].size()==1)return 1;
    for(int x:e[p]){
        if(x==fa[p])continue;
        res*=calc1(S,x);
        res%=mod;
        if(S>>x-2&1)res*=len[x],len[p]=len[x]+1;
        res%=mod;
        sum+=len[x];
    }
    res*=inv[sum];
    res%=mod;
    return res;
}
int calc2(int S,int p){
    int res=0;
    for(int x:e[p]){
        if(x==fa[p])continue;
        res+=calc2(S,x);
        if(S>>x-2&1)continue;
        res+=sz[x];
    }
    return res%mod;
}
void slv(){
    read(n);
    for(int i=1,u,v;i<n;i++){
        read2(u,v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,0);
    int ans=0;
    for(int S=0;S<(1<<n-1);S++){
        if(!chk(S))continue;
        // cout<<calc1(S,1)<<" "<<calc2(S,1)<<endl;
        ans+=calc1(S,1)*calc2(S,1)%mod;
    }
    cout<<ans%mod<<endl;
    for(int i=1;i<=n;i++)e[i].clear();
}
signed main(){
    for(int i=1;i<=5000;i++)inv[i]=qp(i,mod-2);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;read2(c,t);while(t--){
        if(c>5)cout<<0<<endl;
        else slv();

    }
    return 0;
}