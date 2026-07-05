#include<bits/stdc++.h>
#define int long long
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define mid ((l+r)>>1)
#define lowbit(x) ((x)&-(x))
#define pii pair<int,int> 

using namespace std;
const int N=2e5+5,mod=998244353;
inline int read(){
    int x=0,f=1;char c=getchar();
    while(c<'0'||c>'9') {if(c=='-') f=-1;c=getchar();}
    while(c>='0'&&c<='9') {x=x*10+c-'0';c=getchar();}
    return f*x;
}
inline void print(int x){
    if(x>9) print(x/10);
    putchar(x%10+'0');
}
int qpow(int x,int b){
    int res=1;
    while(b){
        if(b&1) res=res*x%mod;
        x=x*x%mod;b>>=1;
    }
    return res;
}
int fac[N],inv[N];
void init(int n){
    fac[0]=1;
    for(int i=1;i<=n;i++) fac[i]=fac[i-1]*i%mod;
    inv[n]=qpow(fac[n],mod-2);
    for(int i=n-1;i>=0;i--) inv[i]=inv[i+1]*(i+1)%mod;
}
int C(int n,int m){
    if(n<m||m<0) return 0;
    return fac[n]*inv[m]%mod*inv[n-m]%mod;
}

struct node{
    int c[2],val,pri,sz;
}t[N];
#undef ls
#undef rs
#define ls(x) t[x].c[0]
#define rs(x) t[x].c[1]
int tot;
int add(int k) {
    t[++tot]=node{0,0,k,rand(),1};
}
void pushup(int x){
    t[x].sz=t[ls(x)].sz+t[rs(x)].sz+1;
}
void split(int now,int k,int &x,int &y) {
    if(!now) return x=y=0,void();
    if(t[now].val<=k) {
        split(rs(now),k,rs(now),y);
        x=now;
    }
    else {
        split(ls(now),k,x,ls(now));
        y=now;
    }
    pushup(now);
}
int merge(int x,int y){
    if(!x||!y) return x+y;
    if(t[x].pri<t[y].pri) {
        rs(x)=merge(rs(x),y);
        pushup(x);
        return x;
    }
    else {
        ls(y)=merge(x,ls(y));
        pushup(y);
        return y;
    }
}
int kth(int k){
    int now=rt;
    while(1) {
        if(t[ls(now)].sz>=k) now=ls(now);
        else if(t[ls(now)].sz+1==k) return t[now].val;
        else k-=(t[ls(now)].sz+1),now=rs(now);
    }
    return 0;
}

struct Bit{
    int t[N],n;
    void add(int x,int sum){
        for(;x<=n;x+=lowbit(x)) t[x]+=sum;
    }
    int query(int x){
        int res=0;
        for(;x;x-=lowbit(x)) res+=t[x];
        return res;
    }
};
int p[N];
signed main(){
    freopen("1.in","w",stdout);
    cout<<0<<' '<<1<<'\n';
    int n=3e4;
    for(int i=0;i<n;i++) p[i]=i;
    srand(time(0));
    random_shuffle(p,p+n,rand());
    cout<<n<<"\n";
    for(int i=0;i<n;i++) cout<<p[i]<<' ';cout<<'\n';
    return 0;
}
