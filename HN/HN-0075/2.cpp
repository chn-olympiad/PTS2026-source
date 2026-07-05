#include<bits/stdc++.h>
using namespace std;
int read(){
    int x=0,f=1;char ch=getchar();
    while(ch>'9'||ch<'0') {if(ch=='-') f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9') {x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
    return x*f;
}
const int N=2e5+5;
struct tree{
    int sum[N<<2],tag[N<<2];
    #define ls x<<1
    #define rs x<<1|1
    void push_up(int x){sum[x]=sum[ls]+sum[rs];}
    void f(int x,int l,int r,int k){
        sum[x]+=(r-l+1)*k;
        tag[x]+=k;
    }
    void push_down(int x){
        if(tag[x]) {
            int mid=(l+r)>>1;
            f(ls,l,mid,tag[x]);
            f(rs,mid+1,r,tag[x])
            tag[x]=0;
        }
    }
    void build(int x,int l,int r){
        if(l==r) {sum[x]=a[l];return ;}
        int mid=(l+r)>>1;
        build(ls,l,mid);
        build(rs,mid+1,r);
        push_up(x);
    }
}
signed main(){
    // freopen(".in" ,"r",stdin );
    // freopen(".out","w",stdout);
    int x=read();
    printf("%d",x);
    return 0;
}