#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=510;
int deg[N],s,c[N];bool mp[N][N];
void init(int c, int t) {return;}
vector<int> vec;
void solve(int now,int n)
{
    vec.push_back(now);
    while(mp[now][c[now]]==0&&c[now]<=n) c[now]++;
    if(c[now]>n) return;
    int ss=0;
    for(int i=1;i<=n;i++) ss+=mp[now][i];
    deg[now]--;deg[c[now]]--;
    mp[now][c[now]]=mp[c[now]][now]=0;
    solve(c[now],n);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) 
{
    if(k==3)
    {
        // freopen("starmap.out","w",stdout);
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) mp[i][j]=1; 
        for(int i=1;i<=n;i++) mp[i][i]=deg[i]=0;
        for(int i=0;i<m;i++) deg[u[i]]++,deg[v[i]]++,mp[u[i]][v[i]]=mp[v[i]][u[i]]=0;
        for(int i=1;i<=n;i++) s+=((n-1-deg[i])&1);
        report(n*(n-1)/2-s/2);
        for(int i=1;i<=n;i++) deg[i]=0,c[i]=1;s=0; 
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(mp[i][j]) deg[i]++;
        for(int i=1;i<=n;i++)
        {
            while(deg[i]&1)
            {
                solve(i,n);
                for(int j=1;j<vec.size();j++)
                    if(vec[j]!=i&&vec[j-1]!=i) invert({vec[j],vec[j-1],i});
                vec.clear();
            }
        }
        for(int i=1;i<=n;i++)
        {
            while(deg[i])
            {
                solve(i,n);
                for(int j=1;j<vec.size();j++)
                    if(vec[j]!=i&&vec[j-1]!=i) invert({vec[j],vec[j-1],i});
                vec.clear();
            }
        }
    }
}