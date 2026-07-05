#include <bits/stdc++.h>
using namespace std;

#define fo(i,l,r) for(int i=(l);i<=(r);++i)
#define fu(i,l,r) for(int i=(l);i<(r);++i)
#define fd(i,r,l) for(int i=(r);i>=(l);--i)
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define pi pair<int,int>
#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define eb emplace_back
#define Size(x) ((int)x.size())

#include "perm.h"

void init(int c,int t) {

} 

const int N=3e4+5;

int A[N],B[N];
int a[N],b[N];
bool bz[N];
vi ans;
struct inter {int l,r,v;};
int tot;
inter c[N];
set<int> emp;
void solve(int l,int r) {
    int L=l+1,R=r,res=l;
    while(L<=R) {
        int mid=(L+R)>>1;
        if(c[mid].r<=c[l].r) res=mid,L=mid+1;
        else R=mid-1;
    } 
    if(res>l) solve(l+1,res);
    int pos=*emp.lower_bound(c[l].l);
    ans[pos]=c[l].v,emp.erase(pos);
    if(res<r) solve(res+1,r);
}
vi perm(int n) {
    fo(i,0,n-1) A[i]=B[i]=0; 
    int p=-1;
    fo(i,1,n-1) {
        int q=query(i,n-1);
        A[i]=q;
        if(q==0) {p=i-1; break;}
    } 
    if(p==-1) p=n-1;
    fo(i,p,n-2) {
        int q=query(0,i);
        B[i]=q;
    } 
    A[0]=n,B[n-1]=n;
    fo(i,0,n-2) a[i]=A[i+1];
    fo(i,1,n-1) b[i]=B[i-1];
    a[n-1]=0,b[0]=0;
    ans=vi(n);
    emp.clear();
    fo(i,0,n-1) bz[i]=0,emp.insert(i);
    ans[p]=0,bz[0]=1,emp.erase(p);
    fo(i,0,n-1) if(i==0 || a[i]!=a[i-1]) ans[i]=a[i],bz[a[i]]=1,emp.erase(i);
    fo(i,0,n-1) if(i==n-1 || b[i]!=b[i+1]) ans[i]=b[i],bz[b[i]]=1,emp.erase(i);
    tot=0;
    fo(i,0,n-1) if(!bz[i]) {
        int L=0,R=0;
        int l=0,r=n-1;
        while(l<=r) {
            int mid=(l+r)>>1;
            if(a[mid]<i) L=mid,r=mid-1;
            else l=mid+1;
        }
        l=0,r=n-1;
        while(l<=r) {
            int mid=(l+r)>>1;
            if(b[mid]<i) R=mid,l=mid+1;
            else r=mid-1;
        }
        c[++tot]={L,R,i};
    }
    sort(c+1,c+1+tot,[](inter x,inter y) {
        if(x.l==y.l) return x.r>y.r;
        return x.l<y.l;
    });
    if(tot) solve(1,tot);
    return ans;
}