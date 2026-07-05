#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
int n;
map<array<int,2>,int> mp;
int qry(int l,int r){
    if(l>r)return 0;
    if(l==0&&r==n-1)return n;
    if(mp.count({l,r}))return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
bool vis[30009];
int L[30009],R[30009],tl,tr;
vector<int> res;
vector<int> perm(int _n) {
    n=_n;
    mp.clear();res.clear();
    res.resize(n,0);
    memset(vis,0,sizeof(vis));
    int t0=0;
    for(int i=n-1;~i;i--)
        if(!qry(0,i)){t0=i+1;break;}
    for(int i=t0,cur=0;i<n;i++)
        if(qry(0,i)>cur)vis[res[i]=cur]=1,cur=qry(0,i);
    for(int i=t0-1,cur=qry(t0,n-1);~i;i--)
        if(qry(i,n-1)>cur)vis[res[i]=cur]=1,cur=qry(i,n-1);
    tl=tr=0;
    for(int i=t0;~i;i--)if(res[i])L[++tl]=res[i];
    for(int i=t0;i<n;i++)if(res[i])R[++tr]=res[i];
    int l=t0,r=t0,ci=1,cj=1;
    vector<int> pos={};
    for(int i=1;i<n;i++){
        if(ci<=tl&&L[ci]==i){
            while(res[l]!=L[ci]){
                l--;
                if(!res[l])pos.push_back(l);
            }
            ci++;
        }
        if(cj<=tr&&R[cj]==i){
            while(res[r]!=R[cj]){
                r++;
                if(!res[r])pos.push_back(r);
            }
            cj++;
        }
        if(!vis[i]){
            res[pos.back()]=i;
            pos.pop_back();
        }
    }
    // for(int i=0;i<n;i++)cout<<res[i]<<' ';cout<<endl;
    return res;
}
