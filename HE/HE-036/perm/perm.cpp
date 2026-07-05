#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=30010;
int lst,it,l,r,L,R;bool vis[N];vector<int> a,vec;
void init(int c, int t) {return;}
std::vector<int> perm(int n) 
{
    // freopen("perm.out","w",stdout);
    lst=-1;it=-1;a.clear();a.resize(n);
    for(int i=0;i<n;i++) a[i]=-1;
    for(int i=n-2;i>=0;i--)
    {
        int v=query(0,i);if(v!=lst) a[i+1]=v,vis[v]=1;
        lst=v;if(v==0) {it=i;break;}
    }
    lst=-1;if(it==-1) a[0]=0,vis[0]=1;
    for(int i=1;i<=it+1;i++)
    {
        int v=query(i,n-1);if(v!=lst) a[i-1]=v,vis[v]=1;
        lst=v;
    }
    // cerr<<query(0,n-2)<<endl;
    for(int i=0;i<n;i++) if(!vis[i]) vec.push_back(i);
    l=0,r=n-1;L=a[l],R=a[r];while(a[l]>0) L=a[l],l++;while(a[r]>0) R=a[r],r--;
    if(a[r]==0) R=0;if(a[l]==0) L=0;
    // cerr<<l<<" "<<r<<endl;
    // for(int i=0;i<n;i++) cerr<<a[i]<<" ";cerr<<endl;cerr<<endl;
    while(a[l]!=0||a[r]!=0)
    {
        if(L>R) {a[l]=vec.back(),vec.pop_back();++l;while(a[l]>0) L=a[l],l++;}
        else {a[r]=vec.back(),vec.pop_back();--r;while(a[r]>0) R=a[r],r--;}
        if(a[r]==0) R=0;if(a[l]==0) L=0;
    }
    // for(int i=0;i<n;i++) cerr<<a[i]<<" ";cerr<<endl;cerr<<endl;
    for(int i=0;i<n;i++) vis[i]=0;
    return a;
}
