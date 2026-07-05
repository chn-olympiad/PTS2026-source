#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define rint register int

void init(int c, int t) {
    return;
}
int n,m,k,p;
vector<int>s;
vector<vector<int> >v;
vector<vector<bool> >a,b;
map<vector<vector<bool> >,int>dis;
map<vector<vector<bool> >,vector<vector<bool> >>pre;
map<vector<vector<bool> >,vector<int> >c;
inline void dfs(rint x){
    if(x==n+1){
        if(s.size()==k)v.push_back(s);
        return ;
    }
    s.push_back(x),dfs(x+1),s.pop_back();
    dfs(x+1);
}
inline void bfs(){
    queue<vector<vector<bool> > >q;
    q.push(a),dis[a]=0;
    while(q.size()){
        a=q.front();
        q.pop();
        for(auto i:v){
            b=a;
            for(auto j:i){
                for(auto k:i){
                    if(j>k){
                        b[j][k]=!b[j][k];
                    }
                }
            }
            if(!dis.count(b)){
                pre[b]=a,c[b]=i;
                dis[b]=dis[a]+1;
                if(dis[b]<p)q.push(b);
            }
        }
    }
}
void starmap(int N,int M,int K,int P,vector<int>U,vector<int>V){
    n=N,m=M,k=K,p=P;
    a.resize(n+1);
    for(rint i=1;i<=n;i++)a[i].resize(i);
    for(rint i=0;i<m;i++){
        rint x=U[i],y=V[i];
        if(x<y)swap(x,y);
        a[x][y]=1;
    }
    dfs(1);
    bfs();
    rint res=0;
    for(auto i:dis){
        rint ans=0;
        for(rint j=1;j<=n;j++){
            for(rint k=1;k<j;k++){
                ans+=i.first[j][k];
            }
        }
        if(res<ans)res=ans,a=i.first;
    }
    report(res);
    while(pre.count(a)){
        invert(c[a]);
        a=pre[a];
    }
}