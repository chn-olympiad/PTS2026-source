#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x)
int o,p0;
map<pii,int> mp;
int q(int l,int r){
    if(mp.find({l,r})!=mp.end()) return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
namespace Solve2{
    vector<int> solve(int n){
        int now=1;
        vector<int> res(n,0),vis(n,0),f(n,0),pos;
        vis[0]=f[0]=1;
        for(int i=1;i<n;i++){
            int x=q(0,i);
            pos.pb(i);
            if(x>now){
                res[i]=now,vis[now]=f[i]=1,pos.pop_back();
                while(now+1<x){
                    int p=pos.back();
                    pos.pop_back(),now++,vis[now]=f[p]=1,res[p]=now;
                }
                now=x;
            }
        }
        int num=0;
        for(int i=0;i<n;i++){
            if(f[i]) continue;
            while(vis[num]) num++;
            res[i]=num,vis[num]=1;
        }
        return res;
    }
}
void init(int c,int t){
    o=c;
}
vector<int> perm(int n){
    mp.clear(),mp[{0,n-1}]=n;
    if(9<=o&&o<=10) return Solve2::solve(n);
    vector<int> res(n,0),vis(n,0),f(n,0),pos;
    int l=0,r=0,now=1,num=0,L=0,R=n-1,mid=0;
    while(L<=R) mid=(L+R)>>1,(q(0,mid)?p0=mid,R=mid-1:L=mid+1);
    l=r=p0,vis[0]=f[l]=1;
    while(l>0&&r<n-1){
        if(q(0,r)>now){
            int x=now;
            while(x<=now) l--,pos.pb(l),x=q(l,r);
            res[l]=now,vis[now]=f[l]=1,pos.pop_back();
            while(now+1<x){
                int p=pos.back();
                pos.pop_back();
                now++,vis[now]=f[p]=1,res[p]=now;
            }
            now=x;
        }
        else{
            int x=now;
            while(x<=now) r++,pos.pb(r),x=q(l,r);
            res[r]=now,vis[now]=f[r]=1,pos.pop_back();
            while(now+1<x){
                int p=pos.back();
                pos.pop_back();
                now++,vis[now]=f[p]=1,res[p]=now;
            }
            now=x;
        }
        // cout<<l<<" "<<r<<endl;
    }
    // cout<<"ss"<<endl;
    if(l>0){
        for(int i=l-1;~i;i--){
            int x=q(i,n-1);
            pos.pb(i);
            if(x>now){
                res[i]=now,vis[now]=f[i]=1,pos.pop_back();
                while(now+1<x){
                    int p=pos.back();
                    pos.pop_back(),now++,vis[now]=f[p]=1,res[p]=now;
                }
                now=x;
            }
        }
    }
    if(r<n-1){
        for(int i=r+1;i<n;i++){
            int x=q(0,i);
            pos.pb(i);
            if(x>now){
                res[i]=now,vis[now]=f[i]=1,pos.pop_back();
                while(now+1<x){
                    int p=pos.back();
                    pos.pop_back(),now++,vis[now]=f[p]=1,res[p]=now;
                }
                now=x;
            }
        }
    }
    // for(int i=0;i<n;i++) cout<<f[i]<<" ";cout<<endl;
    // for(int i=0;i<n;i++) cout<<vis[i]<<" ";cout<<endl;
    // for(int i=0;i<n;i++) cout<<res[i]<<" ";cout<<endl;
    for(int i=0;i<n;i++){
        if(f[i]) continue;
        while(vis[num]) num++;
        res[i]=num,vis[num]=1;
    }
    return res;
}
/*
g++ -std=c++14 -O2 perm.cpp grader.cpp -o run
*/