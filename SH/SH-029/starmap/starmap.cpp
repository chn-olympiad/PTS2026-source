#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(ll i=a;i<=b;i++)
#define rrep(i, a, b) for(ll i=a;i>=b;i--)
const ll N=3009;
void init(int c, int t) {
    return;
}
ll con[N][N];
ll d[N];
vector <vector <int> > ys;
void add(ll a, ll b, ll c){
    vector <int> x;x.clear();x.emplace_back(a);x.emplace_back(b);x.emplace_back(c);
    rep(i, 0, 2)rep(j, 0, 2)if(i!=j)d[x[i]]-=con[x[i]][x[j]];
    rep(i, 0, 2)rep(j, 0, 2)if(i!=j)con[x[i]][x[j]]^=1;
    rep(i, 0, 2)rep(j, 0, 2)if(i!=j)d[x[i]]+=con[x[i]][x[j]];
    ys.emplace_back(x);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
        ys.clear();
    rep(i, 1, n){
        rep(j, 1, n){
            con[i][j]=0;
        }
        d[i]=0;
    }
    rep(i, 0, m-1){
        con[u[i]][v[i]]=con[v[i]][u[i]]=1;
        d[u[i]]++;d[v[i]]++;
    }
    rep(i, 1, n){
        ll cur=1;
        while(cur<=n){
            while(cur<=n&&(con[i][cur]==1||cur==i)){cur++;}
            ll t1=cur;cur++;
            while(cur<=n&&(con[i][cur]==1||cur==i)){cur++;}
            ll t2=cur;cur++;
            if(t1>n||t2>n)break;
            // cout << i << ' ' << t1 << ' ' << t2 << endl;
            add(i, t1, t2);
        }
    }
    ll nm=0;
    rep(i, 1, n){
        nm+=d[i];
    }
    nm/=2;
    // cout << nm << endl;
    report(nm);
    for(vector <int> s:ys){
        invert(s);
    }
}
