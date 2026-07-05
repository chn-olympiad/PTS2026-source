#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int qsm(int k,int c){
    int x=k,sum=1;
    while(c>0){
        if(c%2==1){
            sum=(sum*x)%mod;
        }
        c/=2;
        x=(x*x)%mod;
    }
    return sum;
}
int qm(int x,int y){
    return (x*qsm(y,mod-2))%mod;
}
int gcd(int x,int y){
    if(x%y==0) return y;
    return gcd(y,x%y);
}
int lcm(int x,int y){
    return x*y/gcd(x,y);
}
struct fen{
    int zi;
    int mu;
};
fen jia(fen x,fen y){
    int da=lcm(x.mu,y.mu);
    int xiao=da/x.mu*x.zi+da/y.mu*y.zi;
    if(xiao==0) return {0,1};
    int c=gcd(da,xiao);
    da/=c;
    xiao/=c;
    fen s;
    s.zi=xiao;
    s.mu=da;
    return s;
}
fen jian(fen x,fen y){
    int da=lcm(x.mu,y.mu);
    int xiao=da/x.mu*x.zi-da/y.mu*y.zi;
    if(xiao==0) return {0,1};
    int c=gcd(da,xiao);
    da/=c;
    xiao/=c;
    fen s;
    s.zi=xiao;
    s.mu=da;
    return s;
}
fen cheng(fen x,fen y){
    if(x.zi==0 || y.zi==0) return {0,1};
    int xiao=x.zi*y.zi;
    int da=x.mu*y.mu;
    int c=gcd(da,xiao);
    da/=c;
    xiao/=c;
    fen s;
    s.zi=xiao;
    s.mu=da;
    return s;

}
fen chu(fen x,fen y){
     int xiao=x.zi*y.mu;
    int da=x.mu*y.zi;
    int c=gcd(da,xiao);
    da/=c;
    xiao/=c;
    fen s;
    s.zi=xiao;
    s.mu=da;
    return s;
}
struct node{
    int fa;
    int len;
    int son[5009];
    fen l;
    fen gai;
    fen cha;
    int ga;
}a[5009];
int n,e;
void write(fen x){
    cout<<x.zi<<"/"<<x.mu;
}
void bfs(int p){
    if(p!=1){
        int v=a[p].fa;
        a[p].cha=jian(jia(a[v].cha,{1,1}),a[p].gai);
    }
    for(int i=1;i<=a[p].len;++i){
        bfs(a[p].son[i]);
    }

}
void dfs(int p){
    if(a[p].len==0){
        a[p].l={1,1};
        return ;
    }
    a[p].l={0,1};
    fen sum={0,1};
    for(int i=1;i<=a[p].len;++i){
        int v=a[p].son[i];
        dfs(v);
        sum=jia(sum,a[v].l);
    }
    for(int i=1;i<=a[p].len;++i){
        int v=a[p].son[i];
        a[v].gai=chu(a[v].l,sum);
        a[p].l=jia(a[p].l,cheng(a[v].l,a[v].gai));

    }a[p].l=jia(a[p].l,{1,1});
}

void solve(){
    cin>>n;
    for(int i=1;i<=n;++i){ a[i].len=0;}
    e=0;
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        a[v].fa=u;
        a[u].len++;
        a[u].son[a[u].len]=v;
    }
    dfs(1);

    a[1].cha={0,1};
    for(int i=2;i<=n;++i){
        a[i].ga=qm(a[i].gai.zi,a[i].gai.mu);
    }
    bfs(1);
    fen su={0,1};
    for(int i=2;i<=n;++i){

        su=jia(su,a[i].cha);
    }
    cout<<qm(su.zi,su.mu)<<"\n";
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        solve();
    }
    return 0;
}
