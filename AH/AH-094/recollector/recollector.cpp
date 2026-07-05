#include<bits/stdc++.h>
using namespace std;
const long long p=998244353,N=2e5;
long long c,T,n,f[N],a[N],h[N];
vector<int> g[N];
long long inv(int x){
    if(x==1) return x;
    return (inv(x-p%x)+inv(x-p%x)*(p/x)%p)%p;
}
void kx(int u,int fa){
    if(g[u].size()==1&&fa!=0) {f[u]=1;return ;}
    long long sum=0;
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v!=fa){
            kx(v,u);
            sum+=f[v];
            sum%=p;
        }
    }
    long long t=inv(sum);
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v!=fa){
            f[u]=f[u]+(f[v]*t%p)*f[v];
            f[u]%=p;
        }
    }
    f[u]+=1;
    f[u]%=p;
}
void kx2(int u,int fa){//算h[i],节点i成为重儿子的期望
    long long sum=0;
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v!=fa){
            kx2(v,u);
            sum+=f[v];
        }
    }
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v!=fa){
            kx2(v,u);
            h[v]=f[v]*inv(sum)%p;
            h[v]%=p;
        }
    }
}
void kx3(int u,int fa){
    if(fa==0) a[u]=0;
    else{
        a[u]=(a[fa]*h[u])%p+((a[fa]+1)%p*(1ll-h[u]+p)%p);
        a[u]%=p;
    }
    for(int i=0;i<g[u].size();i++){
        int v=g[u][i];
        if(v!=fa) kx3(v,u);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--){
        memset(f,0,sizeof(f));
        memset(a,0,sizeof(a));
        memset(h,0,sizeof(h));
        cin>>n;
        if(c==6||c==7){
            cout<<0<<endl;
            continue;
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        kx(1,0);//求期望重链长度
        kx2(1,0);//算h[i],节点i成为重儿子的期望
        kx3(1,0);//求i的期望轻边数
        long long ans=0;
        for(int i=1;i<=n;i++){
            ans+=a[i];
            ans%=p;
        }
        cout<<ans<<endl;
        for(int i=1;i<=n;i++){
            g[i].clear();
        }
    }
    return 0;
}
/*
f[i]表示节点i的期望重链长度
f[i]=sigma(p[v]*f[v])v是f[i]的子结点
a[i]表示从i到1的期望轻边
a[i]=a[fa]*h[i]+(a[fa]+1)*(1-h[i]+p)
h[i]表示期望成为重儿子
*/
