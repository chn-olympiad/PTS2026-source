#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
constexpr int N=3e4+4;
void init(int c,int t){}
int p[N];
vector<int>perm(int n){
    memset(p,-1,sizeof(p));
    vector<int>a(n);
    int l=0,r=n-1;
    while(l<r){
        const int mid=l+r>>1;
        int x=query(l,mid);
        // cout<<l<<' '<<mid<<' '<<r<<' '<<x<<'\n';
        if(x)r=mid;
        else l=mid+1;
    }
    a[p[0]=l]=0;
    deque<int>q;
    for(int i=1,L=p[0],R=p[0];i<n;i++)if(!~p[i]){
        int x=query(0,R),len=1;
        // cout<<i<<' '<<x<<'\n';
        if(x>i){
            for(;len;){
                if(L-len<0||(x=query(L-len,R))>i)len>>=1;
                else{
                    for(int j=1;j<=len;j++)q.push_front(L-j);
                    L-=len;
                    len<<=1;
                }
            }
            a[p[i]=--L]=i;
            for(int j=i+1;j<x;j++)a[p[j]=q.front()]=j,q.pop_front();
        }else{
            for(;len;){
                if(R+len>=n||(x=query(L,R+len))>i)len>>=1;
                else{
                    for(int j=1;j<=len;j++)q.push_back(R+j);
                    R+=len;
                    len<<=1;
                }
            }
            a[p[i]=++R]=i;
            for(int j=i+1;j<x;j++)a[p[j]=q.back()]=j,q.pop_back();
        }
    }
    // for(int i=0;i<n;i++)cout<<a[i]<<' ';cout<<'\n';
    return a;
}