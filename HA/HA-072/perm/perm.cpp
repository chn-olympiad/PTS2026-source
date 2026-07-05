#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

const int maxn=30003;

int C,nxt[maxn],pre[maxn],p[maxn],N;

void init(int c, int t){
    C=c;
    return; 
}

void del(int x){
    nxt[pre[x]]=nxt[x];
    pre[nxt[x]]=pre[x];
    nxt[x]=pre[x]=0;
    return;
}

map<pair<int,int>,int>mp;

int Q(int l,int r){
    if(l==0&&r==N-1){
        return N;
    }
    if(mp.find(make_pair(l,r))!=mp.end()){
        return mp[make_pair(l,r)];
    }
    return mp[make_pair(l,r)]=query(l,r);
}

vector<int> perm(int n){
    N=n;
    vector<int>a(n);
    set<int>st;
    mp.clear();
    for(int i=0;i<n;i++){
        a[i]=p[i]=-1;
    }
    int l=0,r=n-1,mid,pos0;
    if(C==9||C==10){
        l=r=pos0=a[0]=0;
    }else{
        while(l<r){
            mid=(l+r)/2;
            if(Q(0,mid)>0){
                r=mid;
            }else{
                l=mid+1;
            }
        }
        pos0=l;
        r=l;
        a[pos0]=0;
        p[0]=pos0;    
    }
    for(int i=1;i<n;i++){
        // cerr<<i<<' ';
        int flag=-1;
        if(p[i]!=-1){
            continue;
        }
        if(l==0){
            flag=1;
        }else if(r==n-1){
            flag=0;
        }else{
            if(Q(0,r)>i){
                flag=0;
            }else{
                flag=1;
            }
        }
        if(flag){
            r++;
            st.insert(r);
            int x=Q(l,r);
            while(x<=i){
                r++;
                st.insert(r);
                x=Q(l,r);
            }
            st.erase(r);
            a[r]=i;
            p[i]=r;
            for(int j=i+1;j<x;j++){
                a[*st.begin()]=j;
                p[j]=*st.begin();
                st.erase(st.begin());
            }
        }else{
            l--;
            st.insert(l);
            int x=Q(l,r);
            while(x<=i){
                l--;
                st.insert(l);
                x=Q(l,r);
            }
            st.erase(l);
            a[l]=i;
            p[i]=l;
            for(int j=i+1;j<x;j++){
                a[*st.begin()]=j;
                p[j]=*st.rbegin();
                st.erase(st.begin());
            }
        }
    }
    return a;
}