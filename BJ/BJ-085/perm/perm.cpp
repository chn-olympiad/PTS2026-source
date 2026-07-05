#include <bits/stdc++.h>
#include "perm.h"
#define rept(i,a,b) for(int i(a);i<=b;++i)
#define pert(i,a,b) for(int i(a);i>=b;--i)
#define rep(i,a,b) for(int i(a);i<b;++i)
#define per(i,a,b) for(int i(a);i>b;--i)
#define ll long long
#define ull unsigned long long
#define fi first
#define se second
#define umap unordered_map
#define uset unordered_set
#define mmap multimap
#define mset multiset
#define lb lower_bound
#define ub upper_bound
#define lowbit(x) ((x)&-(x))
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
using namespace std;
constexpr int N=3e4+10;
int a[N],fa[N];
void init(int c,int t){
    return;
}
int getfa(int x){
    return x==fa[x]?x:fa[x]=getfa(fa[x]);
}
int get_zero(int n){
    int l=0,r=n-1,mid;
    while(l<r){
        mid=l+r>>1;
        if(query(0,mid)) r=mid;
        else l=mid+1; 
    }
    return l;
}
vector<int> perm(int n){
    int L,R;
    vector<int> a;
    a.resize(n);
    rept(i,0,n) fa[i]=i;
    a[L=R=get_zero(n)]=0;
    fa[L]=getfa(L+1);
    rep(i,1,n){
        bool f1=query(0,R)>i;
        bool f2=query(L,n-1)>i;
        if(f1&&f2){
            int p=getfa(L);
            a[p]=i;
            fa[p]=getfa(p+1);
        }else if(f1){
            int l=0,r=L-1,mid;
            while(l<r){
                mid=l+r+1>>1;
                if(query(mid,R)>i) l=mid;
                else r=mid-1;
            }
            a[L=l]=i;
            fa[l]=getfa(l+1);
        }else if(f2){
            int l=R+1,r=n-1,mid;
            while(l<r){
                mid=l+r>>1;
                if(query(L,mid)>i) r=mid;
                else l=mid+1;
            }
            a[R=r]=i;
            fa[r]=getfa(r+1);
        }
    }
    // rep(i,0,n){
    //     cout<<a[i]<<' ';
    // }
    // cout<<'\n';
    return a;
}