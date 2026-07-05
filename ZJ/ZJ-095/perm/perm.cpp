#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
bool vis[N];
void init(int c,int t){;}
#define pii array<int,2> 
vector<pii> e[N];
unordered_map<int,int> mp[N];
int q[N],pos[N];
#define lowbit(x) ((x)&(-(x)))
void upd(int x,int k,int n){x++;while(x<=n) q[x]=max(q[x],k),x+=lowbit(x);}
int qry(int x){x++;int ct=0;while(x) ct=max(ct,q[x]),x-=lowbit(x);return ct;}
set<int> s;
int Query(int l,int r,int n){
    if(mp[l].find(r)!=mp[l].end()) return mp[l][r];
    mp[l][r]=query(l,r),upd(r,mp[l][r],n);
    return mp[l][r];
}
int Query2(int l,int r,int k,int n){// l=0
    if(mp[l].find(r)!=mp[l].end()) return mp[l][r];
    if(qry(r)>k) return k+1;
    auto it=s.lower_bound(r);
    if(it!=s.end()){
        if(qry(*it)<=k) return k;
    }
    mp[l][r]=query(l,r),upd(r,mp[l][r],n);s.insert(r);
    return mp[l][r];
}
vector<int> perm(int n){
    vector<int> ans(n);q[n]=0;s.clear();
    for(int i=0;i<n;i++) vis[i]=q[i]=0,e[i].clear(),mp[i].clear();
    ans[0]=Query(1,n-1,n),vis[ans[0]]=1,pos[ans[0]]=0;
    ans[n-1]=Query(0,n-2,n),vis[ans[n-1]]=1,pos[ans[n-1]]=n-1;
    int l=0,r=n-1,p=0;
    if(!ans[0]||!ans[n-1]) p=pos[0];
    else{
        vis[0]=1;
        while(l<=r){
            int mid=(l+r)>>1;
            if(Query2(0,mid,0,n)) p=mid,r=mid-1;
            else p=l=mid+1;
        }
        ans[p]=0;
    }
    l=r=p;mp[p][p]=0;
    for(int i=1;i<n;i++){
        if(vis[i]){l=min(l,pos[i]),r=max(r,pos[i]);continue;}
        if(Query2(0,r,i,n)>i&&Query(l,r,n)>i){e[l].push_back({-r,i});continue;}
        if(Query2(0,r,i,n)>i){
            l--;
            while(l&&Query(l,r,n)<=i) l--;
            ans[l]=i;vis[i]=1;
        }else{
            r++;
            while(r<n&&Query2(0,r,i,n)<=i) r++;
            ans[r]=i;vis[i]=1;
        }
    }
    // for(int i=0;i<n;i++) cerr<<ans[i]<<" ";cerr<<"\n";
    priority_queue<pii> q;
    for(int i=0;i<n;i++){
        for(auto pp:e[i]) q.push(pp);
        if(!ans[i]&&i!=p){
            ans[i]=q.top()[1];
            q.pop();
        }
    }
    // for(int i=0;i<n;i++) cerr<<ans[i]<<" ";
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
0 1
10
4 7 1 5 9 2 8 0 6 3
*/