#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define fi first
#define se second
#define pb emplace_back

inline ll read(){ ll x; scanf("%lld",&x); return x; }

int cid;

void init(int c, int t) {
    cid=c;
    return;
}

int n,m,k,p;

bool e[505][505];

namespace Ans{
    set<vector<int>>S;
    void clear(){
        S.clear();
    }
    void input(vector<int>vec){
        if(S.count(vec)) S.erase(vec);
        else S.emplace(vec);

        for(int i=0;i<vec.size();i++)
            for(int j=i+1;j<vec.size();j++){
                e[vec[i]][vec[j]]^=1;
                e[vec[j]][vec[i]]^=1;
            }
    }
}

vector<int> add(const vector<int>& A, const vector<int>& B){
    vector<int>ret = A;
    for(auto x: B) ret.pb(x);
    return ret;
}
void get4(int a,int b,int c,int d){
    vector<int>tmp;
    for(int i=1;i<=n;i++){
        if(i==a||i==b||i==c||i==d) continue;
        tmp.pb(i);
        if(tmp.size()==k-2) break;
    }
    Ans::input(add(tmp, {a,b}));
    Ans::input(add(tmp, {b,c}));
    Ans::input(add(tmp, {c,d}));
    Ans::input(add(tmp, {d,a}));
}

void get2(int a,int b,int c){
    vector<int>tmp;
    for(int i=1;i<=n;i++){
        if(i==a||i==b||i==c) continue;
        tmp.pb(i);
        if(tmp.size()==k-1) break;
    }
    Ans::input(add(tmp, {a,b}));
    Ans::input(add(tmp, {b,c}));
    for(int i=0; i<tmp.size(); i+=2)
        get4(a,tmp[i],c,tmp[i+1]);
}

void get3(int a,int b,int c){
    Ans::input({a,b,c});
}
int id[15][15],idt;

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
    ::n=n, ::m=m, ::k=k, ::p=p;
    Ans::clear();

    memset(e,0,sizeof(e));
    for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;

    if(cid<=2){
        // cerr<<"sb"<<endl;
        memset(id,0,sizeof(id));
        idt=0;

        ull yuan=0;
        for(int i=0;i<n;i++)
            for(int j=i+1;j<n;j++){
                id[i][j]=idt++;

                if(e[i+1][j+1]) yuan|=(1ull<<id[i][j]);
            }
        // cerr<<"yuan="<<yuan<<endl;

        vector<pair<ull,vector<int>>>vec;
        for(int s=0;s<(1<<n);s++){
            if(__builtin_popcount(s)==k){
                ull sta=0;
                for(int u=0;u<n;u++)
                    for(int v=u+1;v<n;v++){
                        if((s>>u)&(s>>v)&1) 
                        sta|=(1ull<<id[u][v]);
                    }
                vector<int>ok;
                for(int u=0;u<n;u++)
                    if((s>>u)&1) ok.pb(u+1);
                vec.pb(sta,ok);

                // cerr<<sta<<endl;
            }
        }

        vector<vector<int>>out; int now=0;
        for(int s=0;s<(1<<vec.size());s++){
            ull cur=yuan;
            vector<vector<int>>out2;
            for(int t=0;t<vec.size();t++){
                if((s>>t)&1) cur|=vec[t].fi, out2.pb(vec[t].se);
            }
            if(__builtin_popcountll(cur) > now){
                now = __builtin_popcountll(cur);
                out = out2;
            }
        }
        // cerr<<"now="<<now<<endl;
        report(now);
        for(auto x: out){
            // for(auto v: x) cerr<<v<<" "; cerr<<endl;
            invert(x);
        }
        return;
    }

    // memset(e,0,sizeof(e));
    // get4(1,2,3,4);
    // for(int i=1;i<=n;i++){
    //     for(int j=1;j<=n;j++) cerr<<e[i][j]<<" "; 
    //     cerr<<endl;
    // }


    int all=n*(n-1)/2;
    if(k%4==2){
        report(all);
        // for(int i=0;i<n;i++)
        //     for(int j=i+1;j<n;j++)
        //         if(e[i][j]) {

        //         }
    }else if(k%4==3){
        int ans=0;
        for(int i=1;i<=n;i++){
            int d=0;
            for(int j=1;j<=n;j++){
                if(i!=j) d+=(!e[i][j]);
            }
            ans+=(d&1);
        }
        report(all-(ans/2));
    }else if(k%4==0){
        if((m^all)&1) report(all-1);
        else report(all);
    }else{

        int ans=0;
        for(int i=1;i<=n;i++){
            int d=0;
            for(int j=1;j<=n;j++){
                if(i!=j) d+=(!e[i][j]);
            }
            ans+=(d&1);
        }
        int here=(all-ans/2);
        if((m^here)&1) here--;
        report(here);
        // int ans=0;
        // for(int i=1;i<=n-3;i++){
        //     vector<int>vec;
        //     for(int j=i+1;j<=n;j++){
        //         if(!e[i][j]) vec.pb(j);
        //     }
        //     // cerr<<"vec="<<vec.size()<<" res "<<(vec.size()&1)<<endl;

        //     for(int x=0;x+1<vec.size();x+=2){
        //         int u=vec[x], v=vec[x+1];
        //         int w=i+1; while(w==u || w==v) w++;
        //         get4(i,u,w,v); 
        //     }
        // }

        // int ans=0;
        // for(int i=1;i<=n;i++)
        //     for(int j=i+1;j<=n;j++) ans+=e[i][j];

        // report(ans);
        // for(auto x: Ans::S) invert(x);
    }
}
