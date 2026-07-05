#include "perm.h"
#include <bits/stdc++.h>
// #define int long long
#define Il inline
#define fi first
#define se second
#define vec vector
#define pb push_back
#define IT ::iterator
#define p_q priority_queue

using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef unsigned long long ull;
typedef double db;
const int N=3e4,mod=1e9+7;
const db eps=1e-9;

// bool P1;

int testcase,T,B;
bool vis[N+5],check1;
vec<int>a;
set<int>s;

void init(int c,int t){
    testcase=c,T=t,check1=(9<=testcase&&testcase<=10);
    return;
}

Il void Init(int n){
    s.clear(),a.resize(n),B=(n<=100?10:300);
    for(int i=0;i<n;i++){
        vis[i]=0,s.insert(i);
    }
    return;
}

std::vector<int> perm(int n){
    Init(n);
    int l=1,r=n,lp,rp,t=1;
    if(check1){
        lp=rp=1;
    }else{
        while(l<=r){
            int mid=(l+r)>>1;
            if(query(0,mid-1)){
                r=mid-1;
            }else{
                l=mid+1;
            }
        }
        lp=rp=r+1;
    }
    a[lp-1]=0,s.erase(lp-1);
    while(t<n&&(lp>1||rp<n)){
        bool op;
        if(lp<=1){
            op=1;
        }else if(rp>=n){
            op=0;
        }else{
            int tmp=query(0,rp-1);
            op=(tmp==t);
        }
        if(op){
            while(rp<=n){
                if(rp+B>n||check1){
                    rp++;int x=query(lp-1,rp-1);
                    if(x^t){
                        a[rp-1]=t,s.erase(rp-1);
                        for(int i=t+1;i<x;i++){
                            set<int>IT it=s.lower_bound(lp-1);a[*it]=i,s.erase(it);
                        }
                        t=x;
                        break;
                    }
                }else{
                    rp+=B;int x=query(lp-1,rp-1);
                    if(x^t){
                        rp-=B;
                        for(int i=1;i<=B;i++){
                            rp++;int tx=query(lp-1,rp-1);
                            if(tx^t){
                                a[rp-1]=t,s.erase(rp-1);
                                for(int i=t+1;i<tx;i++){
                                    set<int>IT it=s.lower_bound(lp-1);a[*it]=i,s.erase(it);
                                }
                                t=tx;
                                break;
                            }
                        }
                        break;
                    }
                }
            }
        }else{
            while(lp>=1){
                if(lp-B<1||check1){
                    lp--;int x=query(lp-1,rp-1);
                    if(x^t){
                        a[lp-1]=t,s.erase(lp-1);
                        for(int i=t+1;i<x;i++){
                            set<int>IT it=s.lower_bound(lp-1);a[*it]=i,s.erase(it);
                        }
                        t=x;
                        break;
                    }
                }else{
                    lp-=B;int x=query(lp-1,rp-1);
                    if(x^t){
                        lp+=B;
                        for(int i=1;i<=B;i++){
                            lp--;int tx=query(lp-1,rp-1);
                            if(tx^t){
                                a[lp-1]=t,s.erase(lp-1);
                                for(int i=t+1;i<x;i++){
                                    set<int>IT it=s.lower_bound(lp-1);a[*it]=i,s.erase(it);
                                }
                                t=tx;
                                break;
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    return a;
}

// bool P2;

// signed main(){
//     freopen(".in","r",stdin);
//     freopen(".out","w",stdout);
//     ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
//     // cout<<abs((&P1)-(&P2))/1024/1024;return 0;
//     return 0;
// }