#include<bits/stdc++.h>
#include "perm.h"
const int N=3e4+5;
int len;
std::map<int,int> mp[N];
std::set<int> st;
void init(int c, int t) {
    return;
}
int qw(int l,int r)
{
    if(mp[l][r]==0){
        mp[l][r]=query(l-1,r-1)+1;
    }
    return mp[l][r]-1;
}
int find(int x,int l,int r)
{
    int L,R;
    if(l==1) L=r+1,R=len;
    else if(r==len) L=1,R=l-1;
    else if(mp[1][r]!=0){
        if(qw(1,r)>x) L=1,R=l-1;
        else L=r+1,R=len;
    }
    else if(mp[l][len]!=0){
        if(qw(l,len)>x) L=r+1,R=len;
        else L=1,R=l-1;
    }
    else{
        qw(l,len);
        if(qw(1,r)>x) L=1,R=l-1;
        else L=r+1,R=len;
    }
    while(L!=R){
        int mid=(L+R)>>1;
        if(mid<l){
            if(qw(mid+1,r)>x) L=mid+1;
            else R=mid;
        }
        else{
            if(qw(l,mid)>x) R=mid;
            else L=mid+1;
        }
    }
    return L;
}
std::vector<int> perm(int n) {
    std::vector<int> b;
    len=n;
    st.clear();
    for(int i=1;i<=n;i++){
        st.insert(i);
        mp[i].clear();
        b.push_back(0);
    }
    int l=1,r=n;
    while(l!=r){
        int mid=(l+r)>>1;
        if(qw(l,mid)==0) l=mid+1;
        else r=mid;
    }
    b[l-1]=0;
    st.erase(l);
    int nw=1;
    while(nw<n){
        int x=find(nw,l,r),tmp;
        b[x-1]=nw;
        st.erase(x);
        if(x<l) tmp=qw(x,r);
        else tmp=qw(l,x);
        l=std::min(l,x);
        r=std::max(r,x);
        for(int i=nw+1;i<tmp;i++){
            int y=*st.lower_bound(l);
            b[y-1]=i;
            st.erase(y);
        }
        nw=tmp;
    }
    return b;
}
