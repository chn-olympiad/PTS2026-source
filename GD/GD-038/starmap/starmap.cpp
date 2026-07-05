#include <bits/stdc++.h>
using namespace std;

#define fo(i,l,r) for(int i=(l);i<=(r);++i)
#define fu(i,l,r) for(int i=(l);i<(r);++i)
#define fd(i,r,l) for(int i=(r);i>=(l);--i)
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define pi pair<int,int>
#define fi first
#define se second
#define vi vector<int>
#define pb push_back
#define eb emplace_back
#define Size(x) ((int)x.size())

#include "starmap.h"

#define popc __builtin_popcount
const int N=505;

int cid;

void init(int c,int t) {
    cid=c;
}

int f[N][N];

void starmap(int n,int m,int K,int P,vi U,vi V) {
    if(K==3) {
        auto work=[](int i,int j) -> void {f[i][j]^=1,f[j][i]^=1;};
        fo(i,1,n) fo(j,1,n) f[i][j]=0;
        fo(i,0,m-1) work(U[i],V[i]);
        vector<vi> ans;
        fo(i,2,n-1) fo(j,1,i-1) if(!f[i][j]) {
            ans.pb({i,j,i+1});
            work(i,j);
            work(i,i+1);
            work(j,i+1);
        }
        int lst=0;
        fo(i,1,n-1) {
            if(!f[i][n]) {
                if(lst) {
                    ans.pb({lst,i,n});
                    work(lst,i);
                    work(lst,n);
                    work(i,n);           
                    lst=0;
                }
                else lst=i;
            }
        }
        int cnt=0;
        fo(i,1,n-1) fo(j,i+1,n) cnt+=f[i][j];
        report(cnt);
        for(auto &i:ans) invert(i);
        return;
    }
    fo(i,1,n) fo(j,1,n) f[i][j]=0;
    auto work=[](int i,int j) -> void {f[i][j]^=1,f[j][i]^=1;};
    fo(i,0,m-1) work(U[i],V[i]);
    vector<vi> ans;
    fo(i,2,n-K+2) {
        fo(j,1,i-1) {
            if(!f[i][j]) {
                vi p;
                p.pb(i),p.pb(j);
                fo(k,i+1,i+K-2) p.pb(k);
                fo(k,0,K-1) fo(l,k+1,K-1) work(p[k],p[l]);
                ans.pb(p);
            }           
        }
    }
    // vector<pi> r;
    // fo(i,1,n-K+1) {
    //     int c=0;
    //     fo(j,n-K+2,n) c+=f[i][j];
    //     r.eb(K-1-2*c,i);
    // } 
    // sort(r.begin(),r.end(),greater<>());
    // int s=0;
    // fo(i,n-K+2,n) fo(j,i+1,n) s+=f[i][j];
    // int mx=s,res=Size(ans),now=0,opt=0;
    // for(auto i:r) {
    //     vi p;
    //     p.pb(i.se);
    //     fo(j,n-K+2,n) p.pb(j);
    //     fo(j,0,K-1) fo(k,j+1,K-1) work(p[j],p[k]);
    //     ans.pb(p);
    //     now+=i.fi;
    //     int cur=now;
    //     if(opt) cur+=s;
    //     else cur+=(K-1)*(K-2)/2-s;
    //     if(cur>mx) mx=cur,res=Size(ans);
    //     opt^=1; 
    // }
    
    // fo(i,1,n) fo(j,1,n) f[i][j]=0;
    // fo(i,0,m-1) work(U[i],V[i]);

    // fo(i,0,res-1) {
    //     auto &p=ans[i];
    //     fo(j,0,K-1) fo(k,j+1,K-1) work(p[j],p[k]); 
    // }

    vi ch;
    fu(i,0,1<<n) if(popc(i)==K) ch.pb(i);

    while(1) {
        int mn=1e9,res=0;
        for(auto s:ch) {
            vi p;
            fu(i,0,n) if(s>>i&1) p.pb(i+1);
            int c=0;
            fo(i,0,K-1) fo(j,i+1,K-1) c+=f[p[i]][p[j]];
            if(c<mn) mn=c,res=s;
        } 
        if(K*(K-1)/2-2*mn<=0) break;
        vi p;
        fu(i,0,n) if(res>>i&1) p.pb(i+1);
        fo(i,0,K-1) fo(j,i+1,K-1) work(p[i],p[j]);
        ans.pb(p);
    }

    int cnt=0;
    fo(i,1,n-1) fo(j,i+1,n) cnt+=f[i][j];
    report(cnt);
    if(Size(ans)>P) ans.resize(P);
    for(auto &i:ans) invert(i);
}