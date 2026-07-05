#include<bits/stdc++.h>
#include "starmap.h"
#define rep(i,n) for(int i=0;i<n;i++)
#define forn(i,a,n) for(int i=a;i<n;i++)
#define ford(i,n) for(int i=n-1;i>=0;i--)
#define vi vector<int>
#define fr first
#define se second
#define pii pair<int,int>
#define pb push_back
#define sz(s) (int)(s.size())
#define all(s) s.begin(),s.end()
// #define int long long
#define re return
using namespace std;
void init(int c, int t) {
    return;
}
vi v[510];
bool g[510][510];
void starmap(int n,int m,int k,int p,vi du,vi dv){
    rep(i,n)v[i+1].clear();
    rep(i,n+1)rep(j,n+1)g[i][j]=0;
    rep(i,m){
        g[du[i]][dv[i]]=g[dv[i]][du[i]]=1;
        v[du[i]].pb(dv[i]);
        v[dv[i]].pb(du[i]);
    }
    if(k==2){
        report(n*(n-1)/2);
        forn(i,1,n+1)
        forn(j,i+1,n+1){
            if(!g[i][j]){
                vi ns;
                ns.pb(i);
                ns.pb(j);
                invert(ns);
            }
        }re;
    }
    if(k==3){
        int cnt=0;
        forn(i,1,n+1){
            if((n-1-sz(v[i]))%2)cnt++;
        }
        report(n*(n-1)/2-cnt/2);
        forn(i,1,n+1){
            int lst=-1;
            for(int j=1;j<=n;j++){
                if(j==i)continue;
                if(g[i][j])continue;
                if(lst!=-1){
                    g[i][lst]^=1;
                    g[lst][i]^=1;
                    g[i][j]^=1;
                    g[j][i]^=1;
                    g[lst][j]^=1;
                    g[j][lst]^=1;
                    vi ns;
                    ns.pb(i);
                    ns.pb(j);
                    ns.pb(lst);
                    invert(ns);
                    lst=-1;
                }else lst=j;
            }
        }
        re;
    }
    if(k%2==0){
        int ans=n*(n-1)/2;
        if(ans%2!=m%2&&k%4==0)ans--;
        // cout<<k<<" "<<ans<<" "<<n<<" "<<m<<"\n";
        report(ans);
        re;
    }
    if(k%4==3){
        int cnt=0;
        forn(i,1,n+1){
            if((n-1-sz(v[i]))%2)cnt++;
        }
        report(n*(n-1)/2-cnt/2);
        
        re;
    }
    int c1=0,c2=0;
    forn(i,1,n+1){
        if((n-1-sz(v[i]))%2)c1++;
        c2+=(n-1-sz(v[i]))/2;
    }
    // cout<<c1<<" "<<c2<<" ";
    c2%=2;
    if(c2&&!c1)c2+=2;
    c2=c2*2+c1;
    c2/=2;
    report(n*(n-1)/2-c2);
}
