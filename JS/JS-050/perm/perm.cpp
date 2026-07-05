#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int read(){
    char ch=getchar();
    int n=0,f=1;
    while(!isdigit(ch)){
        if(ch=='-')f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        n=n*10+ch-'0';
        ch=getchar();
    }
    return n*f;
}
int _c;
void init(int c,int t){
    _c=c;
}
map<int,int> mp,mp2;
int n;
int get(int l,int r){
    if(l==0&&r==n-1)return n;
    if(l==0&&mp.count(r))return mp[r];
    if(r==n-1&&mp2.count(l))return mp2[l];
    if(l==0&&mp2.count(r+1)){
        if(mp2[r+1])return mp[r]=0;
    }
    if(r==n-1&&mp.count(l-1)){
        if(mp[l-1])return mp2[l]=0;
    }
    if(l==0){
        return mp[r]=query(l,r);
    }
    if(r==n-1){
        return mp2[l]=query(l,r);
    }
    return query(l,r);
}
vector<int> perm(int _n){
    n=_n;
    //we need to find the 0 first.
    //we only ask prefix and suffix mex...
    mp.clear(),mp2.clear();
    int pos=-1;
    for(int i=n-1;i>=0;i--){
        if(get(0,i)==0){
            pos=i+1;
            break;
        }
    }
    for(int i=pos;i>=0;i--)get(i,n-1);
    vector<int> ans(n,-1);ans[pos]=0;
    map<int,int> wt;
    set<int> st;
    for(int i=pos+1;i<n;i++){
        if(mp[i]!=mp[i-1]){
            ans[i]=mp[i-1];
        }
    }
    for(int i=pos-1;i>=0;i--){
        if(mp2[i]!=mp2[i+1]){
            ans[i]=mp2[i+1];
        }
    }
    for(int i=0;i<n;i++){
        if(ans[i]!=-1){
            wt[ans[i]]=i;
        }
    }
    for(int i=0,ql=pos,qr=pos;i<n;i++){
        if(wt.count(i)){
            if(wt[i]>qr){
                for(int j=qr+1;j<wt[i];j++)st.insert(j);
                qr=wt[i];
            }
            else if(wt[i]<ql){
                for(int j=wt[i]+1;j<ql;j++)st.insert(j);
                ql=wt[i];
            }
        }
        else{
            int v=*st.begin();
            st.erase(st.begin());
            ans[v]=i;
        }
    }
    return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
time ./perm
*/