#include "perm.h"
#include<bits/stdc++.h>
// #define F(i,l,r) for(int i=(l);i<=(r);i++)
using namespace std;
const int num=1100000;
void init(int c, int t) {
    return;
}
int ask(int l,int r){
    return query(l-1,r-1);
}
int a[num];
bool vis[num];
std::vector<int> perm(int n) {
    int p;
    set<int>stn;
    set<int>stp;
    for(int i=0;i<=n-1;i++)stn.insert(i);
    for(int i=1;i<=n;i++)stp.insert(i);
    for(int i=1;i<=n;i++)a[i]=-1;
    for(int i=1;i<=n;i++)if(ask(i,i)==1)p=i;
    int L=p,R=p;
    a[p]=0;
    stn.erase(0);
    stp.erase(p);
    int ls=0;
    while(L!=1||R!=n){
        // cout<<L<<' '<<R<<endl;
        int mx=ask(L,R);
        // cout<<ls<<' '<<mx<<endl;
        if(mx==n)break;
        if(ls+1<mx){
            auto it=stp.upper_bound(L);
            
            vector<int>e;
            for(int i=ls+1;i<=mx-1&&it!=stp.end();i++){
                int x=*it;
                e.push_back(x);
                a[x]=i;
                stn.erase(i);
                it++;
                // cout<<i<<endl;
            }
            for(int g:e)stp.erase(g);
        }
        if(L!=1){
            int l=1,r=L-1,ans=-1;
            while(l<=r){
                int mid=l+r>>1;
                if(ask(mid,R)!=mx){
                    ans=mid;
                    l=mid+1;
                }
                else r=mid-1;
            }
            if(~ans){
                L=ans;
                a[ans]=mx;
                stn.erase(mx);
                stp.erase(ans);
                ls=mx;
                continue;
            }
        }
        if(R!=n){
            int l=R+1,r=n,ans=-1;
            while(l<=r){
                int mid=l+r>>1;
                if(ask(L,mid)!=mx){
                    ans=mid;
                    r=mid-1;
                }
                else l=mid+1;
            }
            if(~ans){
                R=ans;
                a[ans]=mx;
                stn.erase(mx);
                stp.erase(ans);
                ls=mx;
            }
        }
    }
   
    auto it=stp.begin();
    // cout<<stp.size()<<' '<<stn.size()<<endl;
    while(it!=stp.end()){
        int x=*it;
        // cout<<x<<endl;
        a[x]=*stn.begin();
        stn.erase(a[x]);
        it++;
    }
    // cout<<'*'<<endl;
    vector<int>ans;
    for(int i=1;i<=n;i++){
        ans.push_back(a[i]);
    }
    
    return ans;   
}
/*
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

*/