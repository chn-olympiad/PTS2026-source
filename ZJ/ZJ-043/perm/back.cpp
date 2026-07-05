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
        int x=query(0,R);
        // cout<<i<<' '<<x<<'\n';
        if(x>i){
            int l=0,r=L-1;
            while(l<r){
                const int mid=l+r>>1;
                // cout<<l<<' '<<mid<<' '<<r<<' '<<x<<'\n';
                x=query(mid+1,R);
                if(x>i)l=mid+1;
                else r=mid;
            }
            x=query(l,R);
            // cout<<i<<' '<<x<<' '<<L<<' '<<R<<'\n';
            for(int j=L-1;j>=l;j--)q.push_front(j);
            for(int j=i;j<x;j++)a[p[j]=q.front()]=j,q.pop_front();
            // cout<<x<<' '<<l<<'\n';
            L=l;
        }else{
            int l=R+1,r=n-1;
            while(l<r){
                const int mid=l+r>>1;
                // cout<<l<<' '<<mid<<' '<<r<<' '<<x<<'\n';
                x=query(L,mid);
                if(x>i)r=mid;
                else l=mid+1;
            }
            x=query(L,r);
            // cout<<i<<' '<<x<<' '<<L<<' '<<R<<'\n';
            for(int j=R+1;j<=r;j++)q.push_back(j);
            for(int j=i;j<x;j++)a[p[j]=q.back()]=j,q.pop_back();
            // cout<<x<<' '<<r<<'\n';
            R=r;
        }
    }
    // for(int i=0;i<n;i++)cout<<a[i]<<' ';cout<<'\n';
    return a;
}