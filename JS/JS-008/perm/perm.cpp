#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int Op;
void init(int c,int t){
    Op=0;
    if(c>=11&&c<=12)Op=1;
}
map<pair<int,int>,int> mp;
int tot=0;
int qry(int l,int r){
    if(mp.find({l,r})!=mp.end())return mp[{l,r}];
    tot++;
    return mp[{l,r}]=query(l,r);
}
int fl[30005];
std::vector<int> perm(int n){
    tot=0;
    mp.clear();
    int L=0,R=n-2,res=n-1,mid,tt,vl=-1;
    while(L<=R){
        mid=L+R>>1;
        tt=qry(0,mid);
        if(tt>0)res=mid,R=mid-1,vl=tt;
        else L=mid+1;
    }
    // cout<<tot<<'\n';
    int pos0=res;
    if(res==n-1)vl=n;
    for(int i=0;i<n;i++)fl[i]=0;
    for(int i=1;i<vl;i++)fl[i]=1;
    fl[vl]=-1;
    vector<int> ans(n);
    for(int i=0;i<n;i++)ans[i]=-1;
    ans[pos0]=0;
    int now=1,le=pos0,ri=pos0;
    if(Op){
        while(le>0||ri<n-1){
            if(ri==n-1)ans[--le]=now++;
            else if(le==0)ans[++ri]=now++;
            else{
                if(qry(le,ri+1)==now)ans[--le]=now++;
                else ans[++ri]=now++;
            }
        }
        return ans;
    }
    vector<int> rs;
    while(now<n){
        if(ri!=n-1&&fl[now]!=1&&(fl[now]==-1||le==0||(tt=qry(0,ri))==now)){
            int val,res=ri+1;
            while(1){
                val=qry(le,res);
                if(val==now)res++;
                else break;
            }
            ans[res]=now;
            for(int j=ri+1;j<res;j++)rs.push_back(j);
            ri=res;
            for(int j=now+1;j<val;j++)ans[rs.back()]=j,rs.pop_back();
            now=val;
        }
        else{
            int val,res=le-1;
            while(1){
                val=qry(res,ri);
                if(val==now)res--;
                else break;
            }
            ans[res]=now;
            for(int j=le-1;j>res;j--)rs.push_back(j);
            le=res;
            for(int j=now+1;j<val;j++)ans[rs.back()]=j,rs.pop_back();
            for(int j=now+1;j<tt;j++)fl[j]=1;
            fl[tt]=-1;
            now=val;
        }
    }
    // cout<<tot<<'\n';
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
*/