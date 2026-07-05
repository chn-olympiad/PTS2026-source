#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define mxn 30003
#define md 1000000007
#define pb push_back
#define mkp make_pair
#define umap unordered_map
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define rept(i,a,b) for(int i=(a);i<(b);++i)
#define drep(i,a,b) for(int i=(a);i>=(b);--i)
#define pq priority_queue
using namespace std;
void init(int c,int t){
    return;
}
bool b[mxn];
vector<int>perm(int n){
    rept(i,0,n)b[i]=0;
    vector<int>a(n,0);
    int l=0,r=n-1,v1=query(1,n-1),v2=query(0,n-2);
    a[0]=v1,a[n-1]=v2,b[v1]=b[v2]=1;
    if(v1<v2)r--;
    else l++;
    int rt=n-1,ls=max(v1,v2);
    while(l<r){
        // cout<<l<<' '<<r<<":"<<v1<<' '<<v2<<'\n';rept(i,0,n)cout<<a[i]<<' ';cout<<'\n';
        if(v1<v2){
            int v=query(l,r-1);
            if(v>=ls){
                while(b[rt])rt--;
                a[r]=rt,b[rt]=1;
                v2=rt;
            }else{
                a[r]=v,b[v]=1;
                v2=v;
            }
        }else{
            int v=query(l+1,r);
            if(v>=ls){
                while(b[rt])rt--;
                a[l]=rt,b[rt]=1;
                v1=rt;
            }else{
                a[l]=v,b[v]=1;
                v1=v;
            }
        }
        if(v1<v2)r--,ls=min(ls,v2);
        else l++,ls=min(ls,v1);
    }
    return a;
}