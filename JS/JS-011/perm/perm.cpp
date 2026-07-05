#include "perm.h"
#include<bits/stdc++.h>
#define vi vector<int>
#define pii pair<int,int>
#define F first
#define S second
#define rept(i,a,b) for(int i=(a);i<(b);i++)
#define rep(i,n) rept(i,0,n)
#define pb push_back
#define sz(a) ((int)a.size())
#define all(a) a.begin(),a.end()
#define il inline
#define re return
#define db double
#define ld long db
#define de(x) cout<<#x<<"="<<x<<"\n"
// #define int long long
using namespace std;
// const int MOD=998244353,INF=10000000000000000;
template<typename T>void Mx(T&x,T y){if(x<y)x=y;}
template<typename T>void Mi(T&x,T y){if(x>y)x=y;}
void FIO(string s=""){
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
}
int pid;
void init(int c,int t){
    pid=c;
}
vi gt(vi v){
    // for(int i:v)cout<<i<<" ";cout<<"\n";
    int n=sz(v);
    vi ps(n,-1);
    rep(i,n)if(v[i]>=0)ps[v[i]]=i;
    vi vt;
    rep(i,n)if(ps[i]<0)vt.pb(i);
    int x=0,l=ps[0],r=ps[0];
    rept(i,1,n)if(ps[i]>=0){
        if(ps[i]<l){
            l--;
            while(l>ps[i])v[l--]=vt[x++];
        }
        else{
            r++;
            while(r<ps[i])v[r++]=vt[x++];
        }
    }
    while(l>0)v[--l]=vt[x++];
    while(r<n-1)v[++r]=vt[x++];
    re v;
}
vi perm(int n){
    vi res(n,-1);
    if(pid==9||pid==10){
        int la=1,lp=1;
        res[0]=0;
        rept(i,1,n){
            int x=query(0,i);
            if(x>la){
                res[i]=la;la=x;
            }
        }
        re gt(res);
    }
    int l=0,r=n-1;
    while(l<r){
        int m=(l+r)>>1;
        if(query(l,m))r=m;
        else l=m+1;
    }
    res[l]=0;
    if(pid==11||pid==12){
        int x=1;
        while(x<n){
            if(l==0||r==n-1)break;
            if(rand()%2){
                int d=query(0,r);
                rep(_,d-x)res[--l]=x++;
                res[++r]=x++;
            }
            else{
                int d=query(l,n-1);
                rep(_,d-x)res[++r]=x++;
                res[--l]=x++;
            }
        }
        while(l)res[--l]=x++;
        while(r<n-1)res[++r]=x++;
        re res;
    }
    int x=1;
    while(x<n){
        int p=-1;
        if(l&&r<n-1){
            if(query(0,r)==x)p=1;
            else p=0;
        }
        if(l==0)p=1;
        if(r==n-1)p=0;
        int lx=x;
        if(p==1){
            bool fl=0;
            rep(_,4){
                r++;
                int nx=query(l,r);
                if(nx>x){
                    x=nx;
                    fl=1;break;
                }
            }
            while(!fl){
                int nx=query(l,min(r+2,n-1));
                if(nx>x){
                    int nnx=query(l,r+1);
                    if(nnx>x){
                        x=nnx;r++;
                    }
                    else{
                        x=nx;r+=2;
                    }
                    fl=1;break;
                }
                r+=2;
            }
            res[r]=lx;
        }
        else{
            bool fl=0;
            rep(_,4){
                l--;
                int nx=query(l,r);
                if(nx>x){
                    x=nx;
                    fl=1;break;
                }
            }
            while(!fl){
                int nx=query(max(l-2,0),r);
                if(nx>x){
                    int nnx=query(l-1,r);
                    if(nnx>x){
                        x=nnx;l--;
                    }
                    else{
                        x=nx;l-=2;
                    }
                    fl=1;break;
                }
                l-=2;
            }
            res[l]=lx;
        }
        // cout<<l<<","<<r<<","<<lx<<","<<x<<"\n";
    }
    re gt(res);
}