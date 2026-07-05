#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
using namespace std;
const int N=1000010;

ll a[N],s1[N];
vector<ll> v;
vector<int> ans;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    ll L,ls,R,rs;
    L=0,R=n-1,ls=query(1,n-1),rs=query(0,n-2);
    for(int i=0;i<n;i++) a[i]=-1,s1[i]=0;
    while(L<R){
        a[L]=ls,a[R]=rs;
        if(ls<rs){
            ll tmp=rs,tmp2=0;R-=2;
            if(!ls&&tmp==ls+1) break;
            while(L<=R&&(tmp2=query(L,R))==tmp) R--;
            if(L-1==R) break;
            R++,rs=tmp2;
        }
        else{
            ll tmp=ls,tmp2=0;L+=2;
            if(!rs&&tmp==rs+1) break;
            while(L<=R&&(tmp2=query(L,R))==tmp) L++;
            if(L==R+1) break;
            L--,ls=tmp2;
        }
    }
    v.clear();
    for(int i=0;i<n;i++) if(a[i]>=0) s1[a[i]]=1;
    for(int i=0;i<n;i++) if(!s1[i]) v.push_back(i);
    L=0,R=n-1;
    while(L<R){
        if(a[L]<a[R]){
            R--;
            while(a[R]==-1) a[R]=v.back(),v.pop_back(),R--;
        }
        else{
            L++;
            while(a[L]==-1) a[L]=v.back(),v.pop_back(),L++;
        }
    }
    ans.clear();
    for(int i=0;i<n;i++) ans.push_back(a[i]);
    return ans;
}
