// recollector
#include<bits/stdc++.h>
#define int long long
#define mod 998244353
using namespace std;
int T,n,p[200],q[200],siz[30];        //ans=p[141]/q[141]
vector<int> e[30],r[30];
int fp(int a,int b,int mul=1){
    while(b){
        if(b&1) mul=mul*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return mul;
}
void ch(int x){int gcd=__gcd(p[x],q[x]);p[x]/=gcd,q[x]/=gcd;}
void plus1(int x,int y){int lcm=q[x]*q[y]/__gcd(q[x],q[y]);p[x]=p[x]*lcm/q[x]+p[y]*lcm/q[y],q[x]=lcm;ch(x);}
void times1(int x,int y){p[x]*=p[y],q[x]*=q[y];ch(x);}
void dfs(int u){
    p[u]=1;
    int maxp=0,num=0;
    for(auto v:e[u]){
        dfs(v);
        num+=p[v],maxp=max(maxp,p[v]);
    }
    p[u]+=maxp;
    for(auto v:e[u]){
        q[v]=num;
        ch(v);
        q[v+n+n+n+n]=p[v],p[v+n+n+n+n]=q[v];
        q[v+n+n+n+n+n]=q[v],p[v+n+n+n+n+n]=q[v]-p[v];
        ch(v+n+n+n+n+n);
        q[v+n+n+n+n+n+n]=p[v+n+n+n+n+n],p[v+n+n+n+n+n+n]=q[v+n+n+n+n+n];
    }
}
int que[100],head=1,tail=1;
void bfs(){
    que[tail++]=1;
    while(head<=tail){
        int u=que[head];
        r[u].push_back(u);
        for(auto v:e[u]){
            r[v]=r[u];
            que[tail++]=v;
        }
        ++head;
    }
}
void get_ans(int x,int now,int num){
    if(now>=r[x].size()){
        p[x+n+n+n]=num;
        times1(x+n,x+n+n+n);
        plus1(x+n+n,x+n);
        return ;
    }
    // cout<<p[x+n]<<'/'<<q[x+n]<<'\n';
    times1(x+n,r[x][now]);
    // cout<<p[x+n]<<'/'<<q[x+n]<<'\n';
    get_ans(x,now+1,num);
    times1(x+n,r[x][now]+n+n+n+n);
    // cout<<p[x+n]<<'/'<<q[x+n]<<'\n';
    times1(x+n,r[x][now]+n+n+n+n+n);
    // cout<<p[x+n]<<'/'<<q[x+n]<<'\n';
    get_ans(x,now+1,num+1);
    times1(x+n,r[x][now]+n+n+n+n+n+n);
    // cout<<p[x+n]<<'/'<<q[x+n]<<'\n';
    // cout<<'\n';
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(0);
    freopen("recollector.in","r",stdin),freopen("recollector.out","w",stdout);
    cin>>T>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;++i) r[i].clear(),e[i].clear();
        for(int i=1;i<=149;++i) q[i]=1,p[i]=0;
        for(int i=1;i<=n;++i) p[i+n]=1;
        for(int i=1,u,v;i<n;++i,e[u].push_back(v)) cin>>u>>v;
        dfs(1),bfs();
        // for(int i=1;i<=n;++i) cerr<<p[i]<<'/'<<q[i]<<' '<<p[i+n+n+n+n]<<'/'<<q[i+n+n+n+n]<<'\n';
        // for(int i=1;i<=n;++i) {for(auto j:r[i]) cerr<<j<<' ';cerr<<'\n';}
        for(int i=1;i<=n;++i){
            get_ans(i,1,0);
            plus1(141,i+n+n);
            // cout<<p[i+n+n]<<' '<<q[i+n+n]<<'\n';
        }
        // cout<<p[141]<<' '<<q[141]<<'\n';
        cout<<p[141]*fp(q[141],mod-2)%mod<<'\n';
    }
    return 0;
}