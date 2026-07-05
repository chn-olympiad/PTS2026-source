#include "starmap.h" 
#include<bits/stdc++.h>
#define PII std::pair<int,int>
int tp;
void init(int c,int t){
    tp=c;
}
namespace sub5_7{
    const int N=505;
    bool mp[N][N];
    std::vector<int>s;
    std::vector<int>cur;
    void update(int x,int y,int z){ 
        std::vector<int>tmp={x,y,z};
        invert(tmp);
    }
    int sum=0;
    void solve(){
        if(cur.size()<=2) return;
        int len=cur.size();
        sum+=len;
        for(int i=1;i<=len-2;i++)
            update(cur[0],cur[i],cur[i+1]);
    }
    bool inq[N];
    struct edge{
        int to,nxt,val;
    }e[N*N];
    int st[N],num;
    void adde(int x,int y){
        e[++num]={y,st[x],0},st[x]=num;
    }
    void dfs(int u){
        if(inq[u]){
            cur.clear();
            while(1){
                int v=s.back();
                cur.push_back(v);
                s.pop_back();
                inq[v]=0;
                if(v==u) break;
            }
            solve();
        }
        while(st[u]&&e[st[u]].val) st[u]=e[st[u]].nxt;
        if(!st[u]) return;
        inq[u]=1;
        s.push_back(u);
        int v=e[st[u]].to;
        e[st[u]].val=1;
        e[st[u]^1].val=1;
        dfs(v);
    }
    void solve(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)
                mp[i][j]=0;
        for(int i=1;i<=n;i++) st[i]=0;
        num=1;
        for(int i=0;i<m;i++){
            int x=u[i],y=v[i];
            mp[x][y]=1;
            mp[y][x]=1;
        }
        std::vector<int>pos;
        int res=0;
        for(int i=1;i<=n;i++){
            int cnt=0;
            for(int j=1;j<=n;j++)
                cnt+=(i!=j&&!mp[i][j]);
            if(cnt&1)
                pos.push_back(i);
            res+=n-1-(cnt&1);
            for(int j=i+1;j<=n;j++)
                if(!mp[i][j]){
                    adde(i,j);
                    adde(j,i);
                }
        }
        while(!pos.empty()){
            int x=pos.back();
            pos.pop_back();
            int y=pos.back();
            pos.pop_back();
            adde(x,y);
            adde(y,x);
        }
        report(res/2);
        for(int i=1;i<=n;i++) dfs(i);
    }
}
namespace sub2{
    const int N=505;
    int mp[N][N];
    void solve(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
        for(int i=1;i<=n;i++)
            for(int j=1;j<=n;j++)
                mp[i][j]=0;
        for(int i=0;i<m;i++){
            int x=u[i],y=v[i];
            mp[x][y]=1;
            mp[y][x]=1;
        }
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++)
            for(int j=i+1;j<=n;j++)
                if(!mp[i][j]){
                    std::vector<int>tmp={i,j};
                    invert(tmp);
                }
    }
};
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
    if(k==2){
        sub2::solve(n,m,k,p,u,v);
        return;
    }
    sub5_7::solve(n,m,k,p,u,v);
}