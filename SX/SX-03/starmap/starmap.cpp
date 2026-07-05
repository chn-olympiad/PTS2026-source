#include "starmap.h"
#include <bits/stdc++.h>

#define ll long long
#define i128 __int128
#define vei vector<int>
#define pii pair<int,int>
#define pq priority_queue
#define pb push_back
#define fi first
#define se second
#define ub upper_bound
#define lb lower_bound
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;

namespace Sub1{
    const int N=505,P=2e5+5;
    bool e[N][N];
    int id[N],ans,tot,nid[N];
    vector <int> ve[P];
    void solve(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
        memset(e,0,sizeof e),ans=n*(n-1)/2,tot=0;
        for(int i=1;i<=p;i++) ve[i].clear();
        for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
        for(int i=1;i<=n;i++) id[i]=i;
        for(int r=n;r>2;r--){
            int pos=0;
            for(int i=1;i<=r;i++){
                int cnt=0;
                for(int j=1;j<=r;j++) if(i!=j&&e[id[i]][id[j]]==0) cnt++;
                if(cnt%2==0){pos=i;break;}
            }
            if(pos==0) ans--,pos=1;
            int las=0;
            for(int i=1;i<=r;i++){
                if(pos!=i&&e[id[pos]][id[i]]==0){
                    if(las==0) las=i;
                    else{
                        tot++;
                        ve[tot].pb(id[pos]),ve[tot].pb(id[las]),ve[tot].pb(id[i]);
                        e[id[pos]][id[i]]^=1;
                        e[id[pos]][id[las]]^=1;
                        e[id[i]][id[pos]]^=1;
                        e[id[i]][id[las]]^=1;
                        e[id[las]][id[pos]]^=1;
                        e[id[las]][id[i]]^=1;
                        las=0;
                    }
                }
            }
            int nr=0;
            for(int i=1;i<=r;i++) if(i!=pos) nid[++nr]=id[i];
            for(int i=1;i<=nr;i++) id[i]=nid[i];
        }
        if(e[id[1]][id[2]]==0) ans--;
        report(ans);
        for(int i=1;i<=tot;i++) invert(ve[i]);
    }
}
namespace Sub2{
    const int N=30,VV=1<<21;
    int n,V,f[VV],popcount[VV],t[N][N],k,d[N];
    vector <int> x[VV];
    queue <int> q;
    void dfs(int s,int dep,int las){
        // cout<<s<<' '<<dep<<' '<<las<<endl;
        if(dep==k){
            int ss=s;
            for(int i=0;i<k;i++) for(int j=i+1;j<k;j++) s^=1<<t[d[i]][d[j]];
            // cout<<s<<endl;
            if(f[s]) return;
            f[s]=ss;
            q.push(s);
            for(int i=0;i<k;i++) x[s].pb(d[i]);
            return;
        }
        for(int i=las;i<=n;i++) d[dep]=i,dfs(s,dep+1,i+1);
    }
    void solve(int nn,int m,int kk,int p,std::vector<int> u,std::vector<int> v){
        n=nn,k=kk,V=1<<n;
        int tot=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                t[i][j]=tot++;
            }
        }
        while(!q.empty()) q.pop();
        popcount[0]=1;
        for(int i=1;i<V;i++) popcount[i]=popcount[i/2]+(i&1);
        for(int i=0;i<V;i++) f[i]=-1,x[i].clear();
        int s=0;
        for(int i=0;i<m;i++) s^=1<<t[u[i]][v[i]];
        f[s]=0;
        q.push(s);
        while(!q.empty()){
            int s=q.front();
            q.pop();
            dfs(s,0,1);
            if(s==V-1) break;
        }
        int ma=-1,ans=0;
        for(int i=0;i<V;i++){
            if(popcount[i]>ma){
                ma=popcount[i];
                ans=i;
            }
        }
        report(ma);
        while(ans!=s){
            invert(x[ans]);
            ans=f[ans];
        }
    }
}
void init(int c,int t){
    return;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    if(k==3) return Sub1::solve(n,m,k,p,u,v),void();
    else Sub2::solve(n,m,k,p,u,v);
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static -Wall -Wextra -Wshadow
./starmap
0 1 
6 1 3 20
1 2
*/