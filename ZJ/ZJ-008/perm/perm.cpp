#include<bits/stdc++.h>
#include"perm.h"
using namespace std;

int id;

void init(int c,int t){
    id=c;
}

vector<int> perm(int n){
    map<pair<int,int>,int> mp;
    mp[make_pair(0,n-1)]=n;
    auto qry=[&](int l,int r)->int {
        pair<int,int> x(l,r);
        if(mp.count(x))return mp[x];
        else return mp[x]=query(l,r);
    };
    vector<int> ans(n,-1);
    int p0=0;
    while(p0<n&&qry(p0,n-1))p0++;
    p0--;
    ans[p0]=0;
    int l=0,r=p0,val=qry(l,r);
    vector<pair<int,int>> ins;
    while(val<n){
        r++;
        while(r+1<n&&qry(l,r)==val){
            r++;
        }
        ans[r]=val;
        ins.emplace_back(val,r);
        val=qry(l,r);
    }
    l=p0,r=n-1,val=qry(l,r);
    while(val<n){
        l--;
        while(l&&qry(l,r)==val){
            l--;
        }
        ans[l]=val;
        ins.emplace_back(val,l);
        val=qry(l,r);
    }
    l=p0,r=p0;
    sort(ins.begin(),ins.end());
    vector<int> saved;
    for(size_t pos=0;pos<ins.size();pos++){
        auto[val,x]=ins[pos];
        int nval=pos+1==ins.size()?n:ins[pos+1].first;
        if(x<l){
            l--;
            while(x<l)saved.push_back(l),l--;
            for(int i=val+1;i<nval;i++){
                assert(!saved.empty());
                ans[saved.back()]=i;
                saved.pop_back();
            }
        }
        else{
            r++;
            while(r<x)saved.push_back(r),r++;
            for(int i=val+1;i<nval;i++){
                assert(!saved.empty());
                ans[saved.back()]=i;
                saved.pop_back();
            }
        }
    }
    return ans;
}
