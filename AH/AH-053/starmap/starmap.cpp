#include<bits/stdc++.h>
#define rep(i,x,y) for(int i=x;i<=y;i++)
#include "starmap.h"
#define pb push_back
using namespace std;
int cc;
vector<int>G[114514];
int g[505][505];
int gg[505][505];
vector<vector<int> >pa,paa;
int n,m,k,p;
int ans;
const double eps=1e-7,f=0.98;
std::mt19937 rnd(233);
int t[20];

void qf(vector<int> tmp) {
    for(int i=0;i<tmp.size();i++) {
        for(int j=0;j<i;j++) {
            int x=min(tmp[i],tmp[j]),y=max(tmp[i],tmp[j]);
            // g[tmp[i]][tmp[j]]=1-g[tmp[i]][tmp[j]];
            g[y][x]=1-g[y][x];
        }
    }
}
int qry() {
    int c=0;
    rep(i,1,n) {
        rep(j,1,i-1) {
            c+=g[i][j];
        }
    }
    return c;
}
void th() {
    // rep(i,1,n) {
    //     rep(j,1,n) {
    //         g[i][j]=gg[i][j];
    //     }
    // }
    double T=1000;
    int c=0;
    rep(i,1,n) t[i]=i;
    int nowans=0,maxans=0,lastans=qry();
    nowans=maxans=qry();
    paa.clear();
    while(T>=eps) {
        T*=f;
        c++;
        if(paa.size()>=p) break;
        vector<int>tmp;
        // memset(t,0,sizeof(t));

        random_shuffle(t+1,t+n+1);
        rep(i,1,5) swap(t[rnd()%n+1],t[i]);
        rep(i,1,k) tmp.pb(t[i]);
        // for(int i=1;i<=k;i++) {
        //     int x=(rnd()+i*(int)T/2+rnd()+rnd())%n+1;
        //     if(t[x]) continue;
        //     tmp.pb(x);
        //     // t[x]=1;
        // } 
        // for(int i=1;i<=n;i++) {
        //     if(t[i]==0&&(int)tmp.size()<k) {
        //         tmp.pb(i);
        //     }
        // }
        // for(int x:tmp) cout<<x<<' ';
        // cout<<endl;
        qf(tmp);
        nowans=qry();
        // cout<<paa.size();
        // if(paa.size()) cout<<paa.size();
        ans=max(ans,nowans);
        if(nowans>lastans){
            lastans=nowans;
            paa.pb(tmp);
        } else {
            double y=(ans-nowans)*1.0/nowans;
            if(pow(2.7,-y)<=T) {
                // cout<<"chufa"<<T<<endl;
                lastans=nowans;
                paa.pb(tmp);
            } else {
                qf(tmp);
            }
        }
        if(ans==nowans) {
            pa.clear();
            for(auto x:paa) pa.pb(x);
        }
    }
}
void sol1() {
    int cnt=1000;
    while(cnt--) th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    // th();th();th();th();
    th();th();th();th();
    th();th();th();th();
}
void init(int c, int t) {
    cc=c;
    return;
}
void starmap(int N, int M, int K, int P, std::vector<int> u,
    std::vector<int> v) {
    // report(6);
    ans=0;
    n=N,m=M,k=K,p=P;
    rep(i,1,n) G[i].clear();
    pa.clear();
    paa.clear();
    memset(g,0,sizeof(g));
    for(int i=0;i<u.size();i++) {
        int x=u[i],y=v[i];
        G[x].pb(y);
        G[y].pb(x);
        g[x][y]=g[y][x]=1;
    }
    rep(i,1,n) {
        rep(j,1,n) {
            gg[i][j]=g[i][j];
        }
    }
    // cout<<qry()<<' ';
    // if(cc<=4) {
        sol1();
        report(ans);
        // cout<<ans<<endl;
        for(auto x:pa) {
            invert(x);
            // for(auto y:x) cout<<y<<' ';
            // cout<<endl;
            // break;
        }
        return ;
    // } else {
        // sol2();
    // }
    // invert(std::vector<int>{1, 3});
    // invert(std::vector<int>{1, 4});
    // invert(std::vector<int>{2, 4});
    // invert(std::vector<int>{3, 4});
}
