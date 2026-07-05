#include "starmap.h"
#include <bits/stdc++.h>
#define ll long long
using namespace std;

void init(int c, int t) {
    return;
}
ll deg[505],ga[505][505],tg[505][505],vis[505];
ll md(ll a,ll b,ll c){
    // b(k-1)+c
    ll o=a/b;
    if (o*b+c>a)return (o-1)*b+c;
    return o*b+c;
}
void convert(ll a,ll b,ll c){
    vector<int> vv;
    vv.push_back(a);vv.push_back(b);vv.push_back(c);
    ga[a][b]^=1,ga[b][a]^=1;
    ga[b][c]^=1,ga[c][b]^=1;
    ga[a][c]^=1,ga[c][a]^=1;
    invert(vv);
}

mt19937_64 mt(time(0));
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for (ll i=1;i<=n;i++)deg[i]=0;
    for (ll i=1;i<=n;i++)for (ll j=1;j<=n;j++)ga[i][j]=tg[i][j]=0;
    for (ll i=0;i<m;i++){
        deg[u[i]]++;
        deg[v[i]]++;
        //cerr<<u[i]<<","<<v[i]<<"\n";
        ga[u[i]][v[i]]=ga[v[i]][u[i]]=1;
        tg[u[i]][v[i]]=tg[v[i]][u[i]]=1;
    }
    if (k==2){
        report(n*(n-1)/2);
        for (ll i=1;i<=n;i++){
            for (ll j=i+1;j<=n;j++){
                if (!ga[i][j]){
                    vector<int> rr;
                    rr.push_back(i);rr.push_back(j);
                    invert(rr);
                }
            }
        }
    }else if (k==3){
        ll ans=0;
        for (ll i=1;i<=n;i++){
            ll d1=deg[i]%(k-1),d2=(k-1-deg[i]%(k-1))%(k-1);
            ans+=max(md(n-1,k-1,d1),md(n-1,k-1,d2));
        }
        report(ans/2);
        for (ll i=1;i<n;i++){
            for (ll j=i+1;j<n;j++){
                if (!ga[i][j]){
                    convert(i,j,j+1);
                }
            }
        }
        for (ll i=1;i<n;i++){
            for (ll j=i+1;j<n;j++){
                if (!ga[i][n]&&!ga[j][n]){
                    convert(i,j,n);
                }
            }
        }
    }else if (n<=18){
        vector<ll> vv;
        for (ll i=0;i<(1<<n);i++){
            if (__builtin_popcount(i)==k){
                vv.push_back(i);
            }
        }
        ll Q=m;
        vector<vector<int>> op2;
        for (ll _=1;_<=2;_++){
            for (ll j=1;j<=n;j++)for (ll k=1;k<=n;k++)ga[j][k]=tg[j][k];
            ll ans=m;
        vector<vector<int>> op;
        for (ll i=1;i<=p;i++){
            ll dt=0,X=0;
            shuffle(vv.begin(),vv.end(),mt);
            for (ll j:vv){
                ll c=0;
                for (ll a=0;a<n;a++){
                    if (j>>a&1){
                       for (ll b=a+1;b<n;b++){
                            if (j>>b&1){
                                c+=ga[a+1][b+1];
                            }
                        }
                    }
                }
                if (k*(k-1)/2-c-c>dt){
                    dt=k*(k-1)/2-c-c;
                    X=j;
                }
            }
            ans+=dt;
            if (dt==0)break;

                vector<int> pp;
                for (ll a=0;a<n;a++){
                    if (X>>a&1){
                        pp.push_back(a+1);
                       for (ll b=a+1;b<n;b++){
                            if (X>>b&1){
                                ga[a+1][b+1]^=1;
                                ga[b+1][a+1]^=1;
                            }
                        }
                    }
                }
                op.push_back(pp);
        }
        if (ans>Q){
            Q=ans;
            op2=op;
        }
        }

        //cout<< ans<<":"<<n*(n-1)/2<<"\n";
        report(Q);
        for (auto i:op2){
            invert(i);
        }
    }else{
        ll ans=m;
        vector<vector<int>> op;
        for (ll i=1;i<=p;i++){
            ll dt=0;
            vector<int> Q;
            for (ll T=1;T<=10;T++){
                for (ll j=1;j<=n;j++)vis[j]=0;
                vector<int> w;
                for (ll j=1;j<=k;j++){
                    ll x=mt()%n+1;
                    while (vis[x])x=mt()%n+1;
                    w.push_back(x);vis[x]=1;
                }
                ll c=0;
                for (ll a=0;a<w.size();a++){
                       for (ll b=a+1;b<w.size();b++){
                                c+=ga[w[a]][w[b]];

                        }

                }
                if (k*(k-1)/2-c-c>dt){
                    dt=k*(k-1)/2-c-c;
                    Q=w;
                }
            }
            ans+=dt;
            if (dt==0)break;
            for (ll a=0;a<Q.size();a++){
                       for (ll b=a+1;b<Q.size();b++){
                            ga[Q[a]][Q[b]]^=1;
                            ga[Q[b]][Q[a]]^=1;
                        }

                }
                op.push_back(Q);
        }
        report(ans);
        for (auto i:op){
            invert(i);
        }
    }

}

