#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
#define rep(i,s,t) for(ll i=s;i<=t;++i)
#define dep(i,s,t) for(ll i=s;i>=t;--i)
#define endl '\n'
#define pb push_back
#define fst first
#define scd second
#define file(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);

using ll=long long;
using pii=pair<int,int>;
using pll=pair<ll,ll>;

const int N=2e5+10;

void init(int c,int t){}
vector<int> perm(int n){
    vector<int> a(n),ok(n);
    int lst=a[0]=query(1,n-1);
    int l=2;
    while(l<n){
        int t=query(l,n-1);
        if(t!=lst){
            a[l-1]=t;
            ok[l-1]=1;
            lst=t;
        }
        if(t==0){
            --l;break;
        }
        ++l;
    }
    int r=n-3;
    lst=a[n-1]=query(0,n-2);
    while(r>=l){
        int t=query(0,r);
        if(t!=lst){
            a[r+1]=t;
            ok[r+1]=1;
            lst=t;
        }
        if(t==0){
            ++r;break;
        }
        --r;
    }
    // assert(l==r);
    vector<int> t(n);
    rep(i,0,n-1) t[a[i]]=1;
    queue<int> q;
    rep(i,0,n-1) if(!t[i]){
        // cerr<<i<<' ';
        q.push(i);
    }
    ok[0]=ok[n-1]=1;
    // rep(i,0,n-1) cerr<<a[i]<<' ';
    // cerr<<endl;
    // rep(i,0,n-1) cerr<<ok[i]<<' ';
    // cerr<<endl;
    r=l;
    --l;++r;
    vector<int> b(a);
    rep(i,0,n-1){
        if(ok[i]&&!a[i]) break;
        if(!ok[i]) b[i]=b[i-1];
        else b[i]=a[i];
    }
    dep(i,n-1,0){
        if(ok[i]&&!a[i]) break;
        if(!ok[i]) b[i]=b[i+1];
        else b[i]=a[i];
    }
    vector<int> p,pl,pr;
    while(l||r<n-1){
        while(l&&!ok[l]){
            pl.pb(l);--l;
        }
        while(r<n&&!ok[r]){
            pr.pb(r);++r;
        }
        // cerr<<l<<' '<<r<<' '<<a[l]<<' '<<a[r]<<endl;
        if(!l&&r==n-1) break;
        if(l&&(r==n-1||a[l]<a[r])){
            for(int i:pl) p.pb(i);
            pl.clear();
            if(!ok[l+1]){
                a[l+1]=q.front();q.pop();
                ok[l+1]=1;
            }
            for(int i:p){
                if(q.front()>b[l-1]) break;
                if(ok[i]) continue;
                a[i]=q.front();
                ok[i]=1;
                q.pop();
            }
            --l;
        }
        else{
            for(int i:pr) p.pb(i);
            pr.clear();
            if(!ok[r-1]){
                a[r-1]=q.front();q.pop();
                ok[r-1]=1;
            }
            for(int i:p){
                if(q.front()>b[r+1]) break;
                if(ok[i]) continue;
                a[i]=q.front();
                ok[i]=1;
                q.pop();
            }
            ++r;
        }
        // rep(i,0,n-1) cerr<<a[i]<<' ';
        // cerr<<endl;
    }
    // cerr<<"OK";
    for(int i:pl) p.pb(i);
    for(int i:pr) p.pb(i);
    for(int i:p){
        if(!ok[i]){
            a[i]=q.front();
            q.pop();
        }
    }
    return a;
}