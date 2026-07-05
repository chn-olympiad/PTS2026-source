#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define maxn 30004 
#define ll long long
#define frp freopen
#define fio(in,out) frp(in,"r",stdin),frp(out,"w",stdout)
void bug(){cout<<endl;}
template<typename T,typename ... Ts>
void bug(T x,Ts ... y){cout<<x<<" ",bug(y...);}
template<typename T=int>
T read(){
    T res=0,f=1;char c;
    for(;(c=getchar())<'0'||c>'9';c=='-'?f=-f:0);
    while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+c-'0',c=getchar();
    return res*f;
}
vector<int>p;
struct dat{
    int l,r;
    bool operator<(const dat &b)const{
        return l==b.l?r<b.r:l<b.l;
    }
}a[maxn];
const int inf=0x3f3f3f3f;
int C,NUM,f[maxn],t[maxn];
int tr[maxn<<2];
map<pair<int,int>,int>num;
void build(int l,int r,int o){
    tr[o]=l;
    if(l==r)return;
    int mid=l+r>>1;
    build(l,mid,o<<1),build(mid+1,r,o<<1|1);
}
void modify(int l,int r,int o,int i,int v){
    if(l==r){tr[o]=v;return;}
    int mid=l+r>>1;
    if(i<=mid)modify(l,mid,o<<1,i,v);
    else modify(mid+1,r,o<<1|1,i,v);
    tr[o]=min(tr[o<<1],tr[o<<1|1]);
}
int ask(int l,int r,int o,int L,int R){
    if(L<=l&&r<=R)return tr[o];
    int mid=l+r>>1,ret=inf;
    if(L<=mid)ret=ask(l,mid,o<<1,L,R);
    if(mid<R)ret=min(ret,ask(mid+1,r,o<<1|1,L,R));
    return ret;
}
void init(int c,int T){
    C=c;int n=3e4;
    int i,j;
    memset(f,63,sizeof(f));
    f[1]=0,t[1]=1;
    for(i=1;i<=n;++i)for(j=1;j<=i;++j)if(max(f[j],f[i-j])+1<f[i])
        f[i]=max(f[j],f[i-j])+1,t[i]=j;
        // bug("!",f[419]);
    // for(i=1;i<=10;++i)bug("!",f[i],t[i]);
}
int ask(int l,int r){
    if(num.find({l,r})!=num.end())return num[{l,r}];
    ++NUM;
    return num[{l,r}]=query(l,r);
}
vector<int> solve(int n){
    NUM=0;
    int i,l=0,r=n-1,mid,zo,L,R;
    while(l<r)
        mid=t[r-l+1]+l-1,ask(0,mid)>0?r=mid:l=mid+1;
    zo=l,L=R=zo;
    if(zo==0){
        for(i=0;i<n;++i)p[i]=i;
        return p;
    }
    p[zo]=0;
    for(i=1;i<n;++i){
        if(L){
            if(ask(0,R)>i)p[--L]=i;
            else p[++R]=i;
        }
        else {
            p[++R]=i;
        }
    }
    // for(i=0;i<n;++i)printf("%d ",p[i]);puts("");
    return p;
}
vector<int> perm(int n){
    p.resize(n);num.clear();
    if(C>=11&&C<=12)return solve(n);
    int i,l=0,r=n-1,mid,zo,on;
    build(0,n-1,1);
    for(i=0;i<n;++i)p[i]=-1;
    while(l<r)
        mid=t[r-l+1]+l-1,ask(0,mid)>0?r=mid:l=mid+1;
    zo=l;
    p[zo]=0,a[0]={inf,0};
    modify(0,n-1,1,zo,inf);
    int L=zo,R=zo;
    for(i=1;i<n;++i){
        // if(ask(L,R)>i){
        //     a[i]={L,R};
        //     continue;
        // }
        if(ask(0,R)>i){//left
            l=0,r=L;
            while(l<r)
                mid=t[r-l+1]+l,ask(mid,n-1)>i?l=mid:r=mid-1;
            on=l;
        }
        else{
            l=R+1,r=n;
            while(l<r)
                mid=t[r-l+1]+l-1,ask(0,mid)>i?r=mid:l=mid+1;
            on=l;
        }
        if(l==L){
            a[i]={L,R};
            continue;
        }
        a[i]={inf,0},p[on]=i,L=min(L,on),R=max(R,on);
        modify(0,n-1,1,on,inf);
    }
    for(i=0;i<n;++i)if(a[i].l!=inf){
        int x=ask(0,n-1,1,a[i].l,a[i].r);
        p[x]=i,modify(0,n-1,1,x,inf);
    }
    // for(i=0;i<n;++i)printf("%d ",p[i]);puts("");
    return p;
}