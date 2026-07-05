#include<bits/stdc++.h>
#include "starmap.h"
#define REP(i,a,n) for(int i=(a);i<(int)(n);++i)
#define pb push_back
#define pii pair<int,int>
#define all(v) v.begin(),v.end()
#define over(x) {cout<<(x)<<'\n';return;}
using namespace std;
void init(int c,int t){

}
int e[505][505];
int P;
void work(vector<int>t){
    --P;
    if(P<0)return;
    // for(auto i:t)cerr<<i<<' ';
    // cerr<<endl;
    for(auto i:t)for(auto j:t)if(i!=j)e[i][j]^=1;
    for(auto &i:t)++i;
    invert(t);
}
void work2(vector<int>t){
    --P;
    if(P<0)return;
    // for(auto i:t)cout<<i<<' ';
    // cout<<endl;
    for(auto &i:t)++i;
    invert(t);
}
int cur[505],N;
vector<int>t;
vector<pii>mrk;
void dfs(int x){
    while(cur[x]<N){
        if(!e[x][cur[x]])++cur[x];
        else{
            int y=cur[x];++cur[x];
            mrk.pb({x,y});
            e[x][y]=e[y][x]=0;
            dfs(y);
        }
    }
    t.pb(x);
}
int K;
void solve(int x,int y,int z,int w){
    vector<int>T(2,0);
    REP(i,0,N)if(T.size()<K&&i!=x&&i!=y&&i!=z&&i!=w)T.pb(i);
    T[0]=x;T[1]=y;work2(T);
    T[0]=y;T[1]=z;work2(T);
    T[0]=z;T[1]=w;work2(T);
    T[0]=w;T[1]=x;work2(T);
    e[x][y]^=1;e[y][x]^=1;
    e[y][z]^=1;e[z][y]^=1;
    e[z][w]^=1;e[w][z]^=1;
    e[w][x]^=1;e[x][w]^=1;
}
void starmap(int n,int m,int k,int p,vector<int>U,vector<int>V){
    P=p;
    for(auto &i:U)--i;
    for(auto &i:V)--i;
    if(k==3){
        vector<int>deg(n,0);
        for(auto i:U)deg[i]^=1;
        for(auto i:V)deg[i]^=1;
        int cnt=0;
        REP(i,0,n)if(deg[i]!=(n-1)%2)++cnt;
        report(n*(n-1)/2-cnt/2);
        if(n%2==0){
            REP(i,0,n)deg[i]^=1;
        }
        vector<int>T;
        REP(i,0,n)if(deg[i])T.pb(i);
        REP(i,0,n)REP(j,0,n)if(i!=j)e[i][j]=1;
        else e[i][j]=0;
        REP(i,0,T.size()/2)e[T[i*2]][T[i*2+1]]^=1,e[T[i*2+1]][T[i*2]]^=1;
        REP(i,0,m)e[U[i]][V[i]]^=1,e[V[i]][U[i]]^=1;
        vector<int>p(n,-1);
        REP(i,1,n){
            vector<int>T;
            REP(j,0,i)if(e[i][j]){
                if(p[j]!=-1){
                    work({i,j,p[j]});
                    p[p[j]]=-1;p[j]=-1;
                }
            }
            REP(j,0,i)if(e[i][j]){
                T.pb(j);
            }
            int st=0;
            if((int)T.size()%2)p[T[0]]=i,p[i]=T[0],st=1;
            else p[i]=-1;
            while(st<T.size()){
                work({i,T[st],T[st+1]});
                p[T[st]]=T[st+1];p[T[st+1]]=T[st];
                st+=2;
            }
        }
        return;
    }
    if(k==2){
        report(n*(n-1)/2);
        REP(i,0,n)REP(j,0,n)e[i][j]=0;
        REP(i,0,m){
            int x=U[i],y=V[i];
            e[x][y]^=1;e[y][x]^=1;
        }
        REP(i,0,n){
            REP(j,i+1,n)if(!e[i][j])invert({i+1,j+1});
        }
        return;
    }
    int op=0;
    if(k&1){
        vector<int>deg(n,(n-1)%2);
        for(auto i:U)deg[i]^=1;
        for(auto i:V)deg[i]^=1;
        int c=accumulate(all(deg),0ll);
        int res=n*(n-1)/2-c/2;
        if((res-m)%2&&(k-1)%4==0){
            if(c)--res;
            else res-=3;
            U.pb(0),U.pb(0),U.pb(1),V.pb(1),V.pb(2),V.pb(2);
        }
        else if((res-m)%2)op=1;
        // cout<<U.size()<<endl;
        int lst=-1,cnt=0;
        REP(i,0,n)if(deg[i]){
            if(lst!=-1){
                ++cnt;
                U.pb(i);V.pb(lst);
                lst=-1;
            }else lst=i;
        }
        // cout<<"!"<<res<<' '<<m<<endl;
        report(res);
    }else{
        int res=n*(n-1)/2;
        if((res-m)%2&&k%4==0){
            --res;U.pb(0);V.pb(1);
        }
        report(res);
    }
    vector<int>deg(n,(n-1)%2);
    for(auto i:U)deg[i]^=1;
    for(auto i:V)deg[i]^=1;
    REP(i,0,n)REP(j,0,n)e[i][j]=i==j? 0:1;
    REP(i,0,U.size()){
        int x=U[i],y=V[i];
        // if(!e[x][y]||!e[y][x])cerr<<"??"<<endl;
        e[x][y]^=1;e[y][x]^=1;
    }
    // cout<<U.size()<<endl;
    if(k%2==0){
        if((n*(n-1)/2-m)%2&&k%4){
            vector<int>t(k,0);iota(all(t),0);
            work(t);
            REP(i,0,k)deg[i]^=1;
        }
        vector<int>t;
        REP(i,0,n)if(deg[i])t.pb(i);
        // cerr<<"A"<<endl;
        for(int i=0;i<t.size();i+=2){
            vector<int>T;
            T.pb(t[i]);
            REP(j,0,n)if(T.size()<k&&j!=t[i]&&j!=t[i+1])T.pb(j);
            work(T);T[0]=t[i+1];work(T);
        }
        // cerr<<m<<' '<<U.size()<<endl;
        // REP(i,0,n)cerr<<(accumulate(e[i],e[i]+n,0ll))<<endl;
        // cerr<<"B"<<endl;
        deg=vector<int>(n,0);
    }else{
        if(op){
            vector<int>t(k,0);iota(all(t),0);
            work(t);
            REP(i,0,k)deg[i]^=1;
        }
    }
    // REP(i,0,n){
    //     REP(j,0,n)cout<<e[i][j];
    //     cout<<endl;
    // }
    N=n;K=k;
    REP(i,0,n){
        t.clear();REP(i,0,n)cur[i]=0;
        mrk.clear();
        dfs(i);
        for(auto i:mrk)e[i.first][i.second]^=1,e[i.second][i.first]^=1;
        int lst=t[0],l1=-1,l2=-1;
        // for(auto i:t)cout<<i<<' ';
        // cout<<endl;
        for(int j=1;j<t.size();j+=2){
            if(t[j+1]==lst)continue;
            if(t[j+2]==lst){
                if(l1!=-1){
                    // cout<<'!'<<i<<' '<<l1<<' '<<l2<<' '<<t[j]<<' '<<t[j+1]<<endl;
                    if(l1==t[j])solve(i,l2,l1,t[j+1]);
                    else if(l2==t[j])solve(i,l1,l2,t[j+1]);
                    else{
                        solve(l1,i,t[j+1],t[j]);
                        solve(i,t[j],l1,l2);
                    }
                    l1=l2=-1;
                }else l1=t[j],l2=t[j+1];
                ++j;
            }else{
                vector<int>T;T.pb(0);T.pb(0);
                REP(l,0,n)if(T.size()<k&&l!=lst&&l!=t[j]&&l!=t[j+1]&&l!=t[j+2])T.pb(p);
                // cout<<'?'<<endl;
                solve(lst,t[j],t[j+1],t[j+2]);
            }
        }
        if(l1!=-1){
            int x=i+1;
            while(x==l1||x==l2)++x;
            // cout<<'!'<<i<<' '<<l1<<' '<<l2<<endl;
            // REP(i,0,n){
            //     REP(j,0,n){
            //         cout<<e[i][j];
            //     }
            //     cout<<endl;
            // }
            // cout<<"A"<<endl;
            solve(i,l1,x,l2);
        }
    }
}