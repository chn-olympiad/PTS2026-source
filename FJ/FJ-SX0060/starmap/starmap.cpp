#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505,M=2e5+5;
int C,T;
int ans,cnt;
vector<int> re[M];
bool mp[N][N];
struct node
{
    int val,x;
}a[N];
bool vis[1024];
bool cmp(node q,node p)
{
    return q.val>p.val;
}
void init(int c, int t) {
    C=c,T=t;
    return;
}
int maxx=-1;
bool cvis[N][M];
int Count[N][M];
void dfs(int n,int k,int p,int x,int add);
void Chose(int n,int k,int p,int x,int add,int y)
{
    if(y>k)
    {
        int Add=0,sum=0;
        for(int i=1;i<=k;i++) sum+=Count[x][i]*pow(2,Count[x][i]);
        if(vis[sum]) return;
        vis[sum]=1;
        for(int i=1;i<=k;i++)
            for(int j=i+1;j<=k;j++)
                if(mp[Count[x][i]][Count[x][j]]) mp[Count[x][i]][Count[x][j]]=mp[Count[x][j]][Count[x][i]]=0,Add--;
                else mp[Count[x][i]][Count[x][j]]=mp[Count[x][j]][Count[x][i]]=1,Add++;
        dfs(n,k,p,x+1,add+Add);
        vis[sum]=0;
        for(int i=1;i<=k;i++)
            for(int j=i+1;j<=k;j++)
                if(mp[Count[x][i]][Count[x][j]]) mp[Count[x][i]][Count[x][j]]=mp[Count[x][j]][Count[x][i]]=0,Add--;
                else mp[Count[x][i]][Count[x][j]]=mp[Count[x][j]][Count[x][i]]=1,Add++;
        return;
    }
    for(int i=1;i<=n;i++)
        if(!cvis[i][x])
        {
            cvis[i][x]=1;Count[x][y]=i;
            Chose(n,k,p,x,add,y+1);
            cvis[i][x]=0;
        }
}
void dfs(int n,int k,int p,int x,int add)
{
    if(maxx<add)
    {
        maxx=add;
        cnt=x-1;
        for(int i=1;i<x;i++)
        {
            re[i].clear();
            for(int j=1;j<=k;j++) re[i].push_back(Count[i][j]);
        }
    }
    if(x>p||n*(n-1)/2-maxx-ans<k*(k-1)/2||maxx+ans==n*(n-1)/2) return;
    Chose(n,k,p,x,add,1);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ans=m;cnt=0;
    for(int i=1;i<=p;i++) re[i].clear();
    for(int i=1;i<=n;i++) a[i].x=i,a[i].val=n-1;
    for(int i=0;i<m;i++) mp[u[i]][v[i]]=mp[v[i]][u[i]]=1,a[v[i]].val--,a[u[i]].val--;
    if(k!=3&&C>2)
    {
        int add=1,num=0;
        while(add>0&&cnt<p)
        {
            vector<int> use;
            sort(a+1,a+1+n,cmp);
            add=0;num=1;
            for(int i=1;i<=n;i++) vis[i]=0;
            vis[a[1].x]=1;
            for(int i=2;i<=n;i++)
            {
                vis[a[i].x]=0;
                if(!mp[a[1].x][a[i].x])
                {
                    mp[a[1].x][a[i].x]=mp[a[i].x][a[1].x]=1;
                    a[1].val--,a[i].val--;
                    add++,num++,vis[a[i].x]=1;
                    use.push_back(i);
                }
                if(num>=k) break;
            }
            if(num<k)
                for(int i=2;i<=n;i++)
                {
                    if(mp[a[1].x][a[i].x]&&!vis[a[i].x])
                    {
                        mp[a[1].x][a[i].x]=mp[a[i].x][a[1].x]=0;
                        a[1].val++,a[i].val++;
                        add--,num++,vis[a[i].x]=1;
                        use.push_back(i);
                    }
                    if(num>=k) break;
                }
            for(int i=0;i<num-1;i++)
                for(int j=i+1;j<num-1;j++)
                {
                    if(!mp[use[i]][use[j]])
                        mp[use[i]][use[j]]=mp[use[j]][use[i]]=1,a[use[i]].val--,a[use[j]].val--,add++;
                    else
                        mp[use[i]][use[j]]=mp[use[j]][use[i]]=0,a[use[i]].val++,a[use[j]].val++,add--;
                }
            //for(int i=1;i<=n;i++) cout<<a[i].x<<":"<<a[i].val<<endl;
            if(add>0)
            {
                ans+=add;
                cnt++;
                for(int i=1;i<=n;i++)
                    if(vis[a[i].x])
                        re[cnt].push_back(a[i].x);
            }
        }
    }
    else
    {
        dfs(n,k,p,1,0);
        ans+=maxx;
    }
    report(ans);
    for(int i=1;i<=cnt;i++) invert(re[i]);
}
