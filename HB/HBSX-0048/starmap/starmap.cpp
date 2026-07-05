#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N = 1e3+10;
#define pii pair<int,int>
#define pb push_back
#define mp make_pair
#define fi first
#define se second
void init(int c, int t) {
    return;
}
int In[N];
set<pii>s;
set<int>to[N];
int res[N];
vector<pii>ed;
vector<int>tmp;
int d[N][N];
void del(int x){
    for(auto y:to[x]){
        s.erase(mp(In[y],y));
        In[y]--;
        s.insert(mp(In[y],y));
        to[y].erase(x);
    }
}
int ch(int x,int y){
    if(d[x][y]||d[y][x]){return 1;}
    return 0;
}
int nt;
mt19937 rd(time(0));
int calc(){
    for(int i=1;i<=nt;i++){
        res[i]=i;
    }
    shuffle(res+1,res+1+nt,rd);
    ed.clear();
    for(int i=1;i<=nt;i+=2){
        ed.pb(mp(res[i],res[i+1]));
    }
    int ans=0;
    for(auto y:ed){
        for(auto x:ed){
            if(y==x){continue;}
            int sum=ch(x.fi,y.fi)+ch(x.fi,y.se)+ch(x.se,y.fi)+ch(x.se,y.se);
            if(sum<=1){
                ans+=4-sum*2;
            }
        }
    }return ans;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    nt=n;    
    ed.clear();
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            d[i][j]=0;
        }
    }
    for(int i=1;i<=n;i++){
        In[i]=0;to[i].clear();
    }ed.clear();s.clear();
    for(int i=0;i<m;i++){
        In[u[i]]++;In[v[i]]++;
        d[u[i]][v[i]]=d[v[i]][u[i]]=1;
        to[u[i]].insert(v[i]);
        to[v[i]].insert(u[i]);
    }
    if(k==2){
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(d[i][j]==1){continue;}
                invert(vector<int>{i,j});
            }
        }
        return;
    }
    int ans=0;
    for(int i=1;i<=100000;i++){
        ans=max(ans,calc());
    }
    report((ans+m*2)/2);
}
