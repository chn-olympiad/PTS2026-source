#include<bits/stdc++.h>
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

#define N 255
// #define int long long

int id,n,m,a[N],b[N];

namespace bf1{
    bool suc=0;
    vector<int>op,ans;
    deque<int>db;

    inline void dfs(deque<int>d){
        if(suc){
            return;
        }
        if(sz(d)==sz(db)){
            if(d==db){
                suc=1;
                ans=op;
            }
            return;
        }

        auto dl=d,dr=d;
        {
            op.pb(1);
            int x=dl.front();
            dl.pop_front();
            int y=dl.front();
            dl.pop_front();
            dl.push_back(x^y);
            dfs(dl);
        }

        {
            op.pop_back();
            op.pb(2);
            int x=dr.back();
            dr.pop_back();
            int y=dr.back();
            dr.pop_back();
            dr.push_front(x^y);
            dfs(dr);
        }
    }

    inline void sol(){
        suc=0;
        op.clear();
        ans.clear();
        db.clear();

        deque<int>d;
        rep(i,1,n){
            d.pb(a[i]);
        }
        rep(i,1,m){
            db.pb(b[i]);
        }

        dfs(d);

        if(suc){
            cout<<"Yes\n";
            for(int x:op){
                cout<<x<<' ';
            }
            cout<<'\n';
        }
        else{
            cout<<"No\n";
        }
    }
}

inline void sol(){
    cin>>n>>m;

    rep(i,1,n){
        cin>>a[i];
    }
    rep(i,1,m){
        cin>>b[i];
    }

    if(id<=2){
        bf1::sol();
        return;
    }
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);

    int t;
    cin>>id>>t;

    while(t--){
        sol();
    }

    /*
    g++ night.cpp -o night -O2 -std=c++14 -Wall -Wextra -Wshadow
    */

    return 0;
}