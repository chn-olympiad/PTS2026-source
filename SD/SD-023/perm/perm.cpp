#include "perm.h"
#include<bits/stdc++.h>
#define pii pair<int,int>
#define L(i,l,r) for(int i(l);i<=(r);++i)
#define R(i,r,l) for(int i(r);i>=(l);--i)
using namespace std;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    vector<int>p(n,-1);
    vector<int>ql(n,-1);
    vector<int>qr(n,-1);
    vector<int>q(n,0);
    auto ask=[&](int l,int r){
        if(l==0&&r==n-1)
            return n;
        if(l==0){
            if(ql[r]==-1)ql[r]=query(l,r);
            if(ql[r]!=0&&r!=n-1)qr[r+1]=0;
            return ql[r];
        }
        if(r==n-1){
            if(qr[l]==-1)qr[l]=query(l,r);
            if(qr[l]!=0&&l!=0)ql[l-1]=0;
            return qr[l];
        }
        return -1;
    };
    int zr;
    L(i,0,n-1){
        if(ask(i,n-1)==0){
            zr=i-1;
            p[i-1]=0;
            break;
        }
        if(i&&ask(i,n-1)!=ask(i-1,n-1)){
            p[i-1]=ask(i,n-1);
        }   
    }
    R(i,n-1,zr){
        if(i!=n-1&&ask(0,i)!=ask(0,i+1)){
            p[i+1]=ask(0,i);
        }
    }
    L(i,0,n-1)if(p[i]!=-1)q[p[i]]=1;
    vector<int>vec;
    L(i,0,n-1)if(!q[i])vec.push_back(i);
    queue<int>emp;
    vector<pii>ve;
    L(i,0,n-1)if(p[i]!=-1)ve.push_back({p[i],i});
    sort(ve.begin(),ve.end());
    int l=zr-1,r=zr+1,j=0;
    for(auto x:vec){
        while(j<ve.size()&&ve[j].first<x){
            int tmp=ve[j].second;
            while(l>tmp){
                if(p[l]==-1)emp.push(l);
                --l;
            }
            while(r<tmp){
                if(p[r]==-1)emp.push(r);
                ++r;
            }
            ++j;
        }
        int u=emp.front();
        emp.pop(),p[u]=x;
    }
    return p;
}

