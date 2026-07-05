#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int N;
int d[100010];
int lb[510][510],bl[510][510];
struct aaaa{
    vector<int>v;
}ot[1000010];
int tp;
vector<int>w;
struct bbbb{
    vector<int>v;
}g[1000010];
struct cccc{
    int gs,xb;
    bool operator <(const cccc &a)const{
        return gs>a.gs;
    }
}f[1000010];
vector<int>l;
int s;
void dfs(int sx,int gs,int k){
    if(sx==N+1){
        if(gs==k){
            g[++s].v=w;
        }
        return ;
    }
    dfs(sx+1,gs,k);
    if(gs+1<=k){
        w.push_back(sx);
        dfs(sx+1,gs+1,k);
        w.pop_back();
    }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    N=n;
    if(k==3){
        tp=0;
        for(int x=1;x<=n;x++){
            for(int y=1;y<=n;y++){
                lb[x][y]=0;
            }
        }
        for(int x=1;x<=n;x++)d[x]=n-1;
        for(int x=0;x<m;x++){
            lb[u[x]][v[x]]=lb[v[x]][u[x]]=1;
            d[u[x]]--,d[v[x]]--;
        }
        while(1){
            int p=0;
            for(int x=1;x<=n;x++){
                if(d[x]>=2){
                    p=x;
                    break;
                }
            }
            if(p==0)break;
            int q,r,tot=0;
            for(int x=1;x<=n;x++){
                if(x!=p&&lb[p][x]==0){
                    tot++;
                    if(tot==1)q=x;
                    if(tot==2)r=x;
                }
            }
            ot[++tp].v=vector<int>{p,q,r};
            if(lb[p][q]==0)d[p]--,d[q]--;
            else d[p]++,d[q]++;
            if(lb[p][r]==0)d[p]--,d[r]--;
            else d[p]++,d[r]++;
            if(lb[r][q]==0)d[r]--,d[q]--;
            else d[r]++,d[q]++;
            lb[p][q]^=1;lb[q][p]^=1;
            lb[p][r]^=1;lb[r][p]^=1;
            lb[q][r]^=1;lb[r][q]^=1;
        }
        int ans=0;
        for(int x=1;x<=n;x++){
            for(int y=x+1;y<=n;y++)ans+=lb[x][y];
        }
        report(ans);
        for(int x=1;x<=tp;x++){
            invert(ot[x].v);
        }
    }
    else{
        s=0;
        tp=0;
        dfs(1,0,k);
        for(int x=1;x<=n;x++){
            for(int y=1;y<=n;y++){
                lb[x][y]=0;
            }
        }
        for(int x=0;x<m;x++){
            lb[u[x]][v[x]]=lb[v[x]][u[x]]=1;
        }
        while(1){
            int mx=0,p;
            int sx=0,sy=0;
            for(int x=1;x<=n;x++){
                for(int y=1;y<=n;y++)bl[x][y]=lb[x][y];
            }
            for(int x=s;x>=1;x--){
                for(int xx=x-1;xx>=0;xx--){
                    int tot=0;
                    for(int y=0;y<g[x].v.size();y++){
                        for(int z=y+1;z<g[x].v.size();z++){
                            if(lb[g[x].v[y]][g[x].v[z]]==0)tot++;
                            else tot--;
                            lb[g[x].v[y]][g[x].v[z]]^=1;
                        }
                    }
                    for(int y=0;y<g[xx].v.size();y++){
                        for(int z=y+1;z<g[xx].v.size();z++){
                            if(lb[g[xx].v[y]][g[xx].v[z]]==0)tot++;
                            else tot--;
                            lb[g[xx].v[y]][g[xx].v[z]]^=1;
                        }
                    }
                    for(int l=1;l<=n;l++){
                        for(int r=1;r<=n;r++){
                            lb[l][r]=bl[l][r];
                        }
                    }
                    if(tot>0){
                        sx=x,sy=xx;
                        break;
                    }
                }
            }
            if(sx==0&&sy==0)break;
            //cerr<<1;
            ot[++tp].v=g[sx].v;
            ot[++tp].v=g[sy].v;
            for(int y=0;y<g[sx].v.size();y++){
                for(int z=y+1;z<g[sx].v.size();z++){
                    lb[g[sx].v[y]][g[sx].v[z]]^=1;
                    lb[g[sx].v[z]][g[sx].v[y]]^=1;
                }
            }
            for(int y=0;y<g[sy].v.size();y++){
                for(int z=y+1;z<g[sy].v.size();z++){
                    lb[g[sy].v[y]][g[sy].v[z]]^=1;
                    lb[g[sy].v[z]][g[sy].v[y]]^=1;
                }
            }
        }
        int ans=0;
        for(int x=1;x<=n;x++){
            for(int y=x+1;y<=n;y++){
                ans+=lb[x][y];
            }
        }
        report(ans);
        for(int x=1;x<=tp;x++){
            invert(ot[x].v);
        }
    }
}