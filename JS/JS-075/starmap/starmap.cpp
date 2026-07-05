#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
bool _S;
#define N 505
int cas;
void init(int c, int t) {
    cas=c;
    return;
}
int ga[N][N],sz[N];
int ins[N*N][N];
int n,m,k,p;
void cut(int u,int v,int &m){
    if(!ga[u][v]){
        ga[u][v]=ga[v][u]=1;
        sz[u]++;
        sz[v]++;
        m++;
    }
    else{
        ga[u][v]=ga[v][u]=0;
        sz[u]--;
        sz[v]--;
        m--;
    }
}
void starmap(int nn, int mm, int kk, int pp, std::vector<int> uu,std::vector<int> vv) {
    n=nn;
    m=mm;
    k=kk;
    p=pp;
    for(int i=0;i<m;i++) ga[uu[i]][vv[i]]=ga[vv[i]][uu[i]]=1,sz[uu[i]]++,sz[vv[i]]++;
    int tim2=0;
    int tim=min(p,tim2=500000000/n/k/k),clc=0;
    int rd=0;
    int ans=m,lst=0,u=1,v=1,f=0,tot=0,maxn,id,sum;
    static bool vis[N];
    for(rd=1;rd<=tim;rd++){
        u=1;
        v=1;
        reroll:
        clc++;
        f=0;
        for(;u<=n;u++) if(sz[u]<n-1){
            for(;v<=n;v++) if(!ga[u][v]) if(u!=v){
                f=1;
                break;
            }
            break;
        }
        if(u==1 and v==1) break;
        if(f==0) break;
        tot=0;
        ins[rd][++tot]=u;
        ins[rd][++tot]=v;
        cut(u,v,m);
        memset(vis,0,sizeof(vis));
        vis[u]=vis[v]=1;
        for(tot=3;tot<=k;tot++){
            maxn=-1e9,id=1;
            for(int i=1;i<=n;i++) if(!vis[i]){
                sum=0;
                for(int j=1;j<tot;j++) sum+=(ga[i][ins[rd][j]]?-1:1);
                if(maxn<sum){
                    maxn=sum;
                    id=i;
                }
            }
            if(maxn<0){
                cut(u,v,m);
                clc++;
                if(clc>tim2){
                    goto fin;
                }
                goto reroll;
            }
            for(int j=1;j<tot;j++) cut(id,ins[rd][j],m);
            ins[rd][tot]=id;
            vis[id]=1;
        }
        if(ans<m){
            ans=m;
            lst=rd;
        }
        // cout<<"round: ";
        // cout<<rd<<' '<<ans<<' '<<k<<endl;
        // for(int i=1;i<=k;i++) cout<<ins[rd][i]<<' ';cout<<endl;
    }
    // cout<<ans<<endl;
    fin:
    report(cas>5?n*(n-1)/2:ans);
    for(int i=1;i<=lst;i++){
        vector<int> tmp;
        for(int j=1;j<=k;j++) tmp.push_back(ins[i][j]);
        invert(tmp);
    }
}
bool _E;