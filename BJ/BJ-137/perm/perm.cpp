#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
#define CO const
#define PB push_back
using CI=CO int;
using LL=long long;using CL=CO LL;
constexpr int N=3e4+5;
#define FOR(i,l,r) for(int i=(l);i<=(r);++i)
#define FER(i,r,l) for(int i=(r);i>=(l);--i)
int C,zn;
unordered_map<int,int>mp[N];
void init(int c, int t) {
    C=c;
}
int quer(CI l,CI r){
    if(mp[l].count(r))return mp[l][r];
    return mp[l][r]=query(l-1,r-1);
}
int get0(CI l,CI r){
    if(C==9||C==10)return 1;
    if(l==r)return l;
    CI mid=(l+r)/2;
    if(quer(l,mid))return get0(l,mid);
    else return get0(mid+1,r);
}
int a[N];
queue<int>q;
void dfs(CI l,CI r,CI x,CI la){
    if(x==zn)return;
    if(la==0&&l!=1&&quer(l-1,r)>x){
        a[l-1]=x;
        CI p=quer(l-1,r);
        FOR(j,x+1,p-1)a[q.front()]=j,q.pop();
        return dfs(l-1,r,p,1);
    }
    if(la==1&&r!=zn&&quer(l,r+1)>x){
        a[r+1]=x;
        CI p=quer(l,r+1);
        FOR(j,x+1,p-1)a[q.front()]=j,q.pop();
        return dfs(l,r+1,p,0);
    }
    if(quer(l,zn)>x){
       FOR(i,r+1,zn){
           if(i+1<=zn&&quer(l,i+1)==x){
               q.push(i),q.push(i+1),++i;continue;
           }
           if(quer(l,i)==x)q.push(i);
           else{
               a[i]=x;
               CI p=quer(l,i);
               FOR(j,x+1,p-1)a[q.front()]=j,q.pop();
               return dfs(l,i,p,0);
           }
       }
    }else{
       FER(i,l-1,1){
           if(i>=2&&quer(i-1,r)==x){
               q.push(i),q.push(i-1),--i;continue;
           }
           if(quer(i,r)==x)q.push(i);
           else{
               a[i]=x;
               CI p=quer(i,r);
               FOR(j,x+1,p-1)a[q.front()]=j,q.pop();
               return dfs(i,r,p,1);
           }
       }
    }
}
std::vector<int> perm(int n){zn=n;
    FOR(i,1,n)a[i]=0,mp[i].clear();
    int w0=get0(1,n);
    dfs(w0,w0,1,0);
    vector<int>ans;
    FOR(i,1,n)ans.PB(a[i]);
    return ans;
}