#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505;
set<int>s[N];
bool vis[N][N];
int id;
struct Item{
    int x,y,z;
};
vector<Item>ans;
void init(int c, int t) {
    id=c;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ans.clear();
    for(int i=1;i<=n;i++)s[i].clear();
    memset(vis,0,sizeof vis);
    if(id>=5&&id<=7){
        int sum=m-1;
        for(int i=0;i<m;i++){
            vis[u[i]][v[i]]=1,vis[v[i]][u[i]]=1;
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(!vis[i][j]&&i!=j)s[i].insert(j);
            }
        }
        int cnt=0;
        while(1){
            bool flag=0;
            for(int i=1;i<=n;i++){
                while((int)s[i].size()>1){
                    int x=*(s[i].begin());
                    s[i].erase(x);
                    int y=*(s[i].begin());
                    s[i].erase(y);
                    if(s[x].find(y)!=s[x].end())s[x].erase(y),sum+=3;
                    else s[x].insert(y),sum++;
                    if(s[y].find(x)!=s[y].end())s[y].erase(x);
                    else s[y].insert(x);
                    ans.push_back({i,x,y});
                    flag=1;
                }
            }
            if(!flag)break;
        }
        report(sum);
        for(auto p:ans){
            invert(vector<int>{p.x,p.y,p.z});
        }
    }
}
