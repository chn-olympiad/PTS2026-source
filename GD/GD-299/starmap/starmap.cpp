#include<bits/stdc++.h>
#define N 502
#include "starmap.h"
using namespace std;
void init(int c, int t){
    return;
}
int result;
vector<vector<int>>solution;
bool vis[N][N];
void apply(vector<int>V){
    int l=V.size();
    for(int i=0;i<l;i++){
        for(int j=i+1;j<l;j++){
            int u,v;
            u=V[i];
            v=V[j];
            if(u>v)swap(u,v);
            vis[u][v]=!vis[u][v];
        }
    }
}
void even_inv(int u,int v1,int v2,int n,int k){
    if(k==3){
        vector<int>v;
        v.push_back(u);
        v.push_back(v1);
        v.push_back(v2);
        solution.push_back(v);
        apply(v);
        return;
    }
    k-=2;
    vector<int>v;
    v.push_back(u);
    v.push_back(v1);
    int tmp=k;
    for(int i=u;i<=n;i++){
        if(i==u||i==v1||i==v2)continue;
        v.push_back(i);
        tmp--;
        if(!tmp)break;
    }
    solution.push_back(v);
    apply(v);
    v.clear();
    v.push_back(u);
    v.push_back(v2);
    tmp=k;
    for(int i=u;i<=n;i++){
        if(i==u||i==v1||i==v2)continue;
        v.push_back(i);
        tmp--;
        if(!tmp)break;
    }
    solution.push_back(v);
    apply(v);
}
int deg[N];
void three(int &n,int &m,int &k,int &p,vector<int>&u,vector<int>&v){
    solution.clear();
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            vis[i][j]=true;
        }
    }
    for(int i=0;i<m;i++){
        if(u[i]>v[i])swap(u[i],v[i]);
        vis[u[i]][v[i]]=false;
        vis[v[i]][u[i]]=false;
    }
    result=0;
    for(int i=1;i<=n;i++){
        deg[i]=0;
        for(int j=1;j<=n;j++){
            if(i==j)continue;
            if(vis[i][j])deg[i]++;
        }
        if(deg[i]%2==1){
            result++;
        }
    }
    result/=2;
    for(int i=1;i<=n;i++){
        if(deg[i]%2==0)continue;
        for(int j=i+1;j<=n;j++){
            if(deg[j]%2==0)continue;
            vis[i][j]=!vis[i][j];
            vis[j][i]=!vis[j][i];
            deg[i]++;
            deg[j]++;
            break;
        }
    }
    for(int i=1;i<=n-2;i++){
        int lst=0;
        for(int j=i+1;j<=n;j++){
            if(vis[i][j]){
                if(lst){
                    even_inv(i,lst,j,n,k);
                    lst=0;
                }else{
                    lst=j;
                }
            }
        }
    }
}
vector<vector<int>>mv;
vector<int>cur;
void gen(int p,int maxn,int n,int k){
    if(p==k+1){
        mv.push_back(cur);
    }else{
        for(int i=maxn+1;i<=n;i++){
            cur.push_back(i);
            gen(p+1,i,n,k);
            cur.pop_back();
        }
    }
}
vector<int>tmp;
void dfs(int p,int cnt,int n,int pp){
    if(p==mv.size()){
        int cnt=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                cnt+=vis[i][j];
            }
        }
        if(cnt<result){
            result=cnt;
            solution.clear();
            for(int x:tmp){
                solution.push_back(mv[x]);
            }
        }
    }else{
        dfs(p+1,cnt,n,pp);
        if(cnt<pp){
            tmp.push_back(p);
            apply(mv[p]);
            dfs(p+1,cnt+1,n,pp);
            tmp.pop_back();
            apply(mv[p]);
        }
    }
}
void bf(int &n,int &m,int &k,int &p,vector<int>&u,vector<int>&v){
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            vis[i][j]=true;
        }
    }
    for(int i=0;i<m;i++){
        if(u[i]>v[i])swap(u[i],v[i]);
        vis[u[i]][v[i]]=false;
    }
    mv.clear();
    gen(1,0,n,k);
    result=0x3f3f3f3f;
    dfs(0,0,n,p);
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    if(k==2){
        result=0;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                vis[i][j]=true;
            }
        }
        for(int i=0;i<m;i++){
            if(u[i]>v[i])swap(u[i],v[i]);
            vis[u[i]][v[i]]=false;
        }
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!vis[i][j])continue;
                vector<int>w;
                w.push_back(i);
                w.push_back(j);
                solution.push_back(w);
            }
        }
    }else if(k==3){
        three(n,m,k,p,u,v);
    }else if(n<=8){
        bf(n,m,k,p,u,v);
    }else{
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                vis[i][j]=true;
            }
        }
        for(int i=0;i<m;i++){
            if(u[i]>v[i])swap(u[i],v[i]);
            vis[u[i]][v[i]]=false;
            vis[v[i]][u[i]]=false;
        }
        result=0;
        for(int i=1;i<=n;i++){
            int deg=0;
            for(int j=1;j<=n;j++){
                if(i==j)continue;
                if(vis[i][j])deg++;
            }
            if(deg%2==1&&k%2==0){
                result++;
            }
        }
        result/=2;
    }
    report(n*(n-1)/2-result);
    for(auto v:solution){
        // if(n<=6){
        //     for(int x:v){
        //         cerr<<x<<" ";
        //     }
        //     cerr<<"\n";
        // }
        invert(v);
    }
}
