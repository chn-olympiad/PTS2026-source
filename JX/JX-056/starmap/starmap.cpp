#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

#define rep(i,l,r) for(int i=(l);i<=(r);++i)
#define per(i,l,r) for(int i=(r);i>=(l);--i)
#define pr pair<int,int>
#define fi first
#define se second
#define pb push_back
#define all(x) (x).begin(),(x).end()
#define bg(x) (x).begin()
#define ed(x) (x).end()
#define sz(x) (int)(x).size()

#define N 505
// #define int long long

mt19937 rd(919191);
int id,n,m,k,p;

void init(int c, int t) {
    return;
}

vector<int>a;

struct ret{
    int val=0;
    vector<vector<int>>op;
};

inline ret sol(vector<vector<bool>>f){
    ret re;

    rep(t,1,p){
        shuffle(all(a),rd);
        vector<int>ve;
        rep(i,0,k-1){
            ve.pb(a[i]);
            rep(j,i+1,k-1){
                int u=a[i],v=a[j];
                if(u>v){
                    swap(u,v);
                }
                f[u][v]=!f[u][v];
            }
        }

        int tot=0;

        rep(i,1,n){
            rep(j,i+1,n){
                tot+=f[i][j];
            }
        }

        if(tot<re.val){
            rep(i,0,k-1){
                ve.pb(a[i]);
                rep(j,i+1,k-1){
                    int u=a[i],v=a[j];
                    if(u>v){
                        swap(u,v);
                    }
                    f[u][v]=!f[u][v];
                }
            }
        }
        else{
            re.val=tot;
            re.op.pb(ve);
        }
    }

    return re;
}

void starmap(int nn, int mm, int kk, int pp, std::vector<int> u, std::vector<int> v) {
    vector<vector<bool>>f;
    n=nn;
    m=mm;
    k=kk;
    p=pp;

    f.resize(n+1);
    rep(i,1,n){
        f[i].resize(n+1);
    }

    rep(i,0,m-1){
        f[u[i]][v[i]]=1;
        // f[v[i]][u[i]]=0;
    }

    a.clear();
    rep(i,1,n){
        a.pb(i);
    }

    ret ans;

    rep(i,1,666){
        ret re=sol(f);
        if(re.val>ans.val){
            ans=re;
        }
    }

    report(ans.val);
    for(auto &x:ans.op){
        invert(x);
    }
}

/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2-static -Wall -Wextra -Wshadow
*/