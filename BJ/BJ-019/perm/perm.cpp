#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
void init(int c,int t);
int n;
int vl[N],vr[N];
int ans[N];
set<int>s;
void init(int c, int t) {
    return;
}
int qry(int l,int r){
    if(l==1&&r==n)return n;
    else return query(l-1,r-1);
}
void put(int x,int key){
    //cerr<<"put"<<x<<" "<<key<<'\n';
    ans[x]=key;
    s.erase(x);
}
int findr(int l,int r){
    //if(s.empty())cout<<"!!!"<<'\n';
    //cout<<"~"<<'\n';
    auto it=s.lower_bound(l);
    //if(it==s.end())cout<<"??"<<'\n';
    //cout<<(*it)<<'\n';
    return (*it);
}
void solve(int l,int r,int x){
    if(x>=n)return;
    //cerr<<"st"<<l<<" "<<r<<" "<<x<<'\n';
    if(vl[l]>x){
        while(vr[r]<=x)r++;
        //vr[r]>x
        put(r,x);
    }
    else if(vr[r]>x){
        while(vl[l]<=x)l--;
        put(l,x);
    }
    //cerr<<l<<" "<<r<<" "<<x<<" "<<vl[l]<<" "<<vr[r]<<'\n';
    if(vr[r]>x+1&&vl[l]>x+1){
        for(int i=x+1;i<min(vl[l],vr[r]);i++)put(findr(l,r),i);//cerr<<i<<'\n';
        //cout<<"solve"<<'\n';
        solve(l,r,min(vl[l],vr[r]));
    }
    else{
        solve(l,r,x+1);
    }
}
vector<int>perm(int nn){
    n=nn;
    for(int i=1;i<=n;i++)s.insert(i);
    int i;
    for(i=1;i<=n;i++){
        vl[i]=qry(i,n);
        if(vl[i]==0)break;
    }
    i=i-1;
    put(i,0);
    int key=i;
    for(;i<=n;i++){
        vr[i]=qry(1,i);
    }
    solve(key,key,1);
    memset(vl,0,sizeof(vl));
    memset(vr,0,sizeof(vr));
    s.clear();
    vector<int>re;
    for(int i=1;i<=n;i++)re.push_back(ans[i]);//cerr<<ans[i]<<" ";
    memset(ans,0,sizeof(ans));
    //cout<<"::"<<'\n';
    return re;
}
