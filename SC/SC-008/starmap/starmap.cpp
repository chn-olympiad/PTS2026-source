#include "starmap.h"
#include <bits/stdc++.h> 
using namespace std;
const int maxn=5e2+10;

int id,T;
void init(int c,int t){
    id=c,T=t;
}
bitset<maxn> is[maxn];

int _n;
pair<int,int> chk(int k){

    for(int i=1;i<=_n;i++){
        for(int j=i+1;j<=_n;j++){
            int p=(is[i]&is[j]).count(),q=(is[i]^is[j]).count()-is[i][j]*2;
            int res=_n-p-q-2;
            int mx;
            if(res>=k) mx=2*k;
            else if(res+q>=k) mx=2*res;
            else mx=2*res-2*(k-res-q);
            if(mx>0) return make_pair(i,j);
        }        
    }
    return make_pair(0,0);
}
pair<int,int> qwq;

int decode(bool f){
    if(f) return -1;
    else return 1;
}
bool cmp(int i,int j){
    int f=decode(is[qwq.first][i])+decode(is[qwq.second][i]);
    int g=decode(is[qwq.first][j])+decode(is[qwq.second][j]);
    return f>g;
}
vector<vector<int> > sum,st1;

bool vis[maxn][maxn];
int dis[1<<22];

int mx=0;
bool chk1(int d){
    int f=0,cnt=0,cnt1=0;
    for(int i=1;i<=_n;i++){
        for(int j=i+1;j<=_n;j++){
            f+=(vis[i][j]<<cnt);
            cnt++,cnt1+=vis[i][j];
        }
    }
   // fprintf(stderr,"%d %d\n",f,st1.size());
    if(d>dis[f]) return true;
    if(mx<cnt1) mx=cnt1,sum=st1;
    dis[f]=d;return false;
}
vector<int> use;

void change(int k,int op){
    vector<int> f;
    for(int i=0;i<_n;i++){
        if(1&(k>>i)){
            for(int j=i+1;j<_n;j++){
                if(1&(k>>j)){
                    vis[i+1][j+1]=!vis[i+1][j+1];
                }
            }
            f.push_back(i+1);
        }
    }
    if(op) st1.push_back(f);
    else st1.pop_back();

}


void dfs(int d,int lim){
    if(chk1(d)) return;
    for(int i=lim;i<use.size();i++){
        change(use[i],1);
        dfs(d+1,i+1);
        change(use[i],0);
    }
}

int st;
void dfs1(int x,int lim){
    if(x==0){
        use.push_back(st);
        return;
    }
    for(int i=lim;i<_n;i++){
        st+=1<<(i);
        dfs1(x-1,i+1);
        st-=(1<<i);
    }
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    _n=n;
    if(n<=2){
        memset(vis,0,sizeof(vis));
        for(int i=0;i<m;i++) vis[u[i]][v[i]]=vis[v[i]][u[i]]=true;
        for(int i=0;i<1<<(n*(n-1)/2);i++) dis[i]=0x3f3f3f3f;
        dfs1(k,0);
        //fprintf(stderr,"qwq\n");
        dfs(0,0);
        report(mx);
        for(int i=0;i<sum.size();i++) invert(sum[i]);
        return;
    }

    sum.clear();
    for(int i=1;i<=n;i++){
        is[i].reset();
    }
    for(int i=0;i<u.size();i++){
        is[u[i]].set(v[i]),is[v[i]].set(u[i]);
    }
    if(k==2){
        report(min(n*(n-1)/2,m+p));
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!is[i][j]){
                    vector<int> res;
                    res.push_back(i),res.push_back(j);
                    invert(res);
                }
            }
        }
        return;
    }
    while(p--){
        qwq=chk(k-1);
        //fprintf(stderr,"%d %d\n",qwq.first,qwq.second);
        if(qwq.first==0) break;
        vector<int> res;
        for(int i=1;i<=n;i++) if(i!=qwq.first&&i!=qwq.second) res.push_back(i);
        sort(res.begin(),res.end(),cmp);
        vector<int> ans;
        for(int j=0;j<k-1;j++) ans.push_back(res[j]),is[qwq.first][res[j]].flip(),is[qwq.second][res[j]].flip(),is[res[j]][qwq.first].flip(),is[res[j]][qwq.second].flip();
        ans.push_back(qwq.first),sum.push_back(ans),ans.pop_back();
        ans.push_back(qwq.second),sum.push_back(ans);
    }

    int cnt=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            cnt+=is[i][j];
        }
    }
    report(cnt);
    for(int i=0;i<sum.size();i++) invert(sum[i]);
}