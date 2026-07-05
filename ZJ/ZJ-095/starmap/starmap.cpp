#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=555;
bool mp[N][N],tmap[N][N];
int C;bool flag,vis[N];
void init(int c,int t){C=c;}
void dfs(int x,int k,int n,bool op){
    if(!k){
        vector<int> p;
        for(int i=1;i<=n;i++) if(vis[i]) p.push_back(i);
        int tot=0;
        for(int i=0;i<k;i++)
            for(int j=i+1;j<k;j++)
                if(mp[i][j]) tot++;
        if(tot>k*(k-1)/2-tot) return;
        for(int i=0;i<k;i++)
            for(int j=0;j<k;j++)
                mp[i][j]^=1;
        // if(!op) invert(p);
        return;
    }
    if(x>n) return;
    vis[x]=0,dfs(x+1,k,n,op),vis[x]=1,dfs(x+1,k-1,n,op);
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) mp[i][j]=0;
    for(int i=0;i<m;i++) mp[u[i]][v[i]]=mp[v[i]][u[i]]=1;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) tmap[i][j]=mp[i][j];
    if(5<=C&&C<=7){
        vector<array<int,3> > op;
        bool ok=1;
        while(p&&ok){
            ok=0;
            for(int i=1;i<=n;i++)
                for(int j=i+1;j<=n;j++)
                    for(int q=j+1;q<=n&&p;q++)
                        if(mp[i][j]+mp[j][q]+mp[q][i]<=1){
                            p--;
                            mp[i][j]^=1,mp[j][i]^=1;
                            mp[j][q]^=1,mp[q][j]^=1;
                            mp[q][i]^=1,mp[i][q]^=1;
                            op.push_back({i,j,q});
                            ok=1;
                        }
        }
        int tot=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++) if(mp[i][j]) tot++;
        report(tot);
        for(auto pp:op){
            vector<int> tmp;
            tmp.push_back(pp[0]);
            tmp.push_back(pp[1]);
            tmp.push_back(pp[2]);
            invert(tmp);
        }
    }else if(C==1||C==2){
        flag=1;
        while(flag){
            flag=0;
            dfs(1,k,n,1);
        }
        int tot=0;
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++) if(mp[i][j]) tot++;
        report(tot);
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) mp[i][j]=tmap[i][j];
        flag=1;
        while(flag){
            flag=0;
            dfs(1,k,n,0);
        }
    }
}
/*
g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
*/