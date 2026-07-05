#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505;
int opt;
void init(int c,int t)
{
    if(c>=5&&c<=7)
    {
        opt=1;
    }
}
void report(int c);
void invert(std::vector<int> s);
int deg[N],head[N],now[N],num=1;
bool a[N][N],vis[N*N*2];
struct edge{
    int to,next;
}g[N*N*2];
int b[N*N],pos;
void dfs(int u)
{
    for(int &i=now[u];i;i=g[i].next)
    {
        if(vis[i]) continue;
        vis[i]=vis[i^1]=1;
        int v=g[i].to;
        dfs(v);
    }
    b[++pos]=u;
}
void addd(int u,int v)
{
    num++;
    g[num].to=v;
    g[num].next=head[u];
    head[u]=num;
}
void starmap(int n, int m, int k, int p, vector<int> _u,vector<int> _v)
{
    if(opt==1)
    {
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
                a[i][j]=1;
            deg[i]=n-1;
        }
        for(int i=0;i<m;i++)
        {
            int u=_u[i],v=_v[i];
            deg[u]--,deg[v]--;
            a[u][v]=0;
        }
        int cnt=0;
        for(int i=1;i<=n;i++)
            cnt+=(deg[i]&1);  
        //assert(~cnt&1);  
        //cout<<"?"<<n*(n-1)/2-cnt/2<<endl;
        report(n*(n-1)/2-cnt/2);
        for(int i=1;i<=n;i++)
        {
            if(deg[i]&1)
            {
                bool flag=0;
                for(int j=i+1;j<=n;j++)
                {
                    if((deg[j]&1))
                    {
                        a[i][j]^=1;
                        deg[i]--,deg[j]--;
                        flag=1;
                        break;
                    }
                }
                assert(flag);
            }
        }        
        for(int i=2;i<=num;i++) vis[i]=0;
        num=1;
        for(int i=1;i<=n;i++) head[i]=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=i+1;j<=n;j++)
            {
                if(a[i][j])
                {
                    addd(i,j),addd(j,i);
                }
            }
        }
        for(int i=1;i<=n;i++) now[i]=head[i];
        for(int i=1;i<=n;i++)
        {
            if(now[i])
            {
                pos=0;
                dfs(i);
                //cout<<"::"<<pos<<endl;
                for(int i=2;i<pos-1;i++)
                {
                    vector<int> c;
                    if(b[1]==b[i]||b[1]==b[i+1]) continue;
                    c.push_back(b[1]);
                    c.push_back(b[i]);
                    c.push_back(b[i+1]);
                    
                    invert(c);
                }
            }
        }
    }
}
