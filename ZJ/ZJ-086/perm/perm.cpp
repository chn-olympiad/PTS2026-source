#include<bits/stdc++.h>
#include "perm.h"
#define mid (l+r>>1)
using namespace std;
constexpr int N=3e4+5;
int c0,T,c[N],q[N],tl;
vector<int> b;
bitset<N> flag;
struct Node{
    int mex,pos,op;
}a[N];
void init(int c,int t){
    return c0=c, T=t, void(); 
}
int find0(int l,int r){
    if(l==r) return l;
    return (query(l,mid)?find0(l,mid):find0(mid+1,r));
}
vector<int> perm(int n){
    int p;
    b={}, b.resize(n), flag.reset();
    if(c0==9||c0==10) p=0;
    else p=find0(0,n-1);
    b[p]=0, flag.set(0), b[0]=query(1,n-1), flag.set(b[0]), b[n-1]=query(0,n-2), flag.set(b[n-1]);
    int x=p, y=p, siz=0, cnt=0;
    while(x>0&&y<n-1){
        x--, a[++siz]={query(x,y),x,1};
        y++, a[++siz]={query(x,y),y,0};
    }
    while(x>0) x--, a[++siz]={query(x,y),x,1};
    while(y<n-1) y++, a[++siz]={query(x,y),y,0};
    int lst=0;
    for(int i=2;i<=siz;i++)
        if(a[i].mex!=a[i-1].mex){
            b[a[i].pos]=a[i-1].mex, flag.set(a[i-1].mex);
            for(int j=lst+1;j<i;j++)
                if(!b[a[j].pos]) q[++tl]=a[j].pos;
            if(a[i-1].mex+1<=a[i].mex-1){
                for(int v=a[i-1].mex+1;v<a[i].mex;v++){
                    if(v==b[0]||v==b[n-1]) continue;
                    b[q[tl]]=v, flag.set(v), tl--;
                }
            }
            lst=i;
        }
    for(int i=0;i<n;i++)
        if(!flag[i]) c[++cnt]=i;
    for(int i=0;i<n;i++)
        if(i!=p&&!b[i]) b[i]=c[cnt--];
    return b;
}
