#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int sid,int T){}
const int N=505;
int deg[N],id[N],tot;
bitset<N> G[N];
vector<int> opt[N*N];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    tot=0;
    for(int i=1;i<=n;++i) G[i].reset(),deg[i]=0,id[i]=i;
    for(int i=0;i<m;++i){
        if(u[i]>v[i]) swap(u[i],v[i]);
        G[u[i]][v[i]]=1,++deg[u[i]],++deg[v[i]];
    }
    for(int i=1;i<=p;++i){
        sort(id+1,id+n+1,[](int x,int y){
            return deg[x]<deg[y];
        });
        opt[tot]=vector<int>(id+1,id+k+1);
        int dlt=0;
        for(int i=0;i<k;++i){
            for(int j=i+1;j<k;++j){
                int u=opt[tot][i],v=opt[tot][j];
                if(u>v) swap(u,v);
                if(G[u][v]) --dlt,--deg[u],--deg[v];
                else ++dlt,++deg[u],++deg[v];
                G[u][v]=G[u][v]^1;
                // fprintf(stderr,"%d %d\n",u,v);
            }
        }
        // fprintf(stderr,"%d\n",dlt);
        if(dlt<=0) break;
        m+=dlt,++tot;
    }
    // fprintf(stderr,"%d\n",m);
    report(m);
    for(int i=0;i<tot;++i) invert(opt[i]);
}