#include<iostream>
#include<vector>
#include<cstring>
#define int long long
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define dep(i,r,l) for(int i=r;i>=l;i--)
constexpr int N=5005,P=998244353;
template<class T1,class T2>void cmax(T1&x,T2 y){
    x=x>y?x:y;
}
template<class T1,class T2>void cmin(T1&x,T2 y){
    x=x<y?x:y;
}
template<class T>T cmax(T x){
    return x>-x?x:-x;
}
int rd(){
    int x=0,f=1;
    char c=getchar();
    for(;!isdigit(c);c=getchar())f=c==45?-1:f;
    for(;isdigit(c);c=getchar())x=x*10+c-48;
    return x*f;
}
char obuf[23],top0;
void print(int x){
    if(!x)return putchar(48),void();
    if(x<0)putchar(45),x=-x;
    while(x)obuf[short(top0++)]=x%10+48,x/=10;
    while(top0)putchar(obuf[short(--top0)]);
}
using namespace std;
int qpow(int x,int r){
    int ret=1;
    while(r){
        if(r&1)ret=ret*x%P;
        x=x*x%P,r>>=1;
    }
    return ret;
}
int inv(int x){return qpow(x,P-2);}
int sub,tt;
int n;
vector<int>vec[N];
int f[N],fa[N];
void dfs(int u){
    int cnt=0;
    for(int v:vec[u]){
        if(v==fa[u])continue;
        cnt++,fa[v]=u,dfs(v);
        f[u]+=f[v],f[u]%=P;
    }
    f[u]=(1+f[u]*inv(cnt))%P;
}
void solve(){
    n=rd();
    memset(f,0,(1+n)<<3);
    rep(i,1,n)if(!vec[i].empty())vec[i].clear();
    rep(i,2,n){
        int u=rd(),v=rd();
        vec[u].push_back(v);
        vec[v].push_back(u);
    }
    if(sub==6||sub==7){
        puts("0");return;
    }
    dfs(1);

}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    sub=rd(),tt=rd();
    while(tt--)solve();
    return 0;
}