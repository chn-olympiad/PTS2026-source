#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c,int t){
    //do nothing
    // if(9<=c&&c<=10)f=1;
}
vector<int> ans;
map<pair<int,int>,int> mp;
int _query(int l,int r){if(l==r&&ans[l]!=-1)return ans[l]==0?1:0;return query(l,r);}//brute
int __query(int l,int r,int n){
    if(l==0&&r==n-1)return n;
    if(mp.find(make_pair(l,r))!=mp.end())return mp[make_pair(l,r)];
    return mp[make_pair(l,r)]=_query(l,r);
}
vector<int> perm(int n){
    mp.clear();
    set<int> pos;
    ans.resize(n);
    for(auto &x:ans)x=-1;
    //Um_nik
    int r=0;
    for(int i=n-1;~i;i--){
        if(!__query(0,i,n)){
            r=i+1;
            break;
        }
    }
    int p=r,q=r;
    ans[r]=0;
    // bool lst_update=1;
    for(int i=1;i<n;i=min(__query(p,n-1,n),__query(0,q,n))){
        if(
            __query(0,q,n)>i
            //this check?
            // lst_update?__query(0,q)>i:!(__query(p,n-1)>i)
        ){
            // lst_update=1;//change p
            while(__query(p,n-1,n)==i)p--,pos.insert(p);
            for(int x=i;x<min(__query(p,n-1,n),__query(0,q,n));x++){
                auto a=pos.lower_bound(p);
                ans[*a]=x;
                pos.erase(a);
            }
        }
        else{
            // lst_update=0;//change q
            while(__query(0,q,n)==i)q++,pos.insert(q);
            for(int x=i;x<min(__query(p,n-1,n),__query(0,q,n));x++){
                auto a=pos.upper_bound(q);
                a--;
                ans[*a]=x;
                pos.erase(a);
            }
        }
    }
    return ans;
}
//OHHHHHHHHHHHH 100pts