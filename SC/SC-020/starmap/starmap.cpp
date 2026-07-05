#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c,int t)
{}
int deg[501],Map[501][501],vis[501];
void Invert(vector<int>vec)
{
    invert(vec);
    for(int i=0;i<vec.size();i++)
        for(int j=0;j<i;j++)
            Map[vec[i]][vec[j]]^=1,
            Map[vec[j]][vec[i]]^=1;
}
void _Invert(vector<int>vec)
{
    for(int i=0;i<vec.size();i++)
        for(int j=0;j<i;j++)
            Map[vec[i]][vec[j]]^=1,
            Map[vec[j]][vec[i]]^=1;
}
int get(int x)
{return x*x+9*x+5;}
vector<vector<int>>ans;
mt19937 rnd(clock());
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            Map[i][j]=0;
    for(int i=1;i<=n;i++)
        deg[i]=vis[i]=0;
    for(int i=0;i<m;i++)
        ++deg[u[i]],
        ++deg[v[i]];
    if(k==3)
    {
        int tot=0;
        for(int i=1;i<=n;i++)
            tot+=(deg[i]&1)==(n&1);
        report(n*(n-1)/2-tot/2);
        for(int i=0;i<m;i++)
            Map[u[i]][v[i]]=Map[v[i]][u[i]]=1;
        for(int i=1;i<=n;i++)
        {
            int cnt=0;
            for(int j=i+1;j<=n;j++)
                cnt+=!Map[i][j];
            int x=i+1,y=i+2;
            while(cnt>1)
            {
                while(Map[i][x])
                    ++x;
                y=x+1;
                while(Map[i][y])
                    ++y;
                Invert({i,x,y});
                x=y+1;
                cnt-=2;
            }
            if(cnt==0)
                continue;
            int nxt=i+1,now=i+1;
            while((deg[nxt]&1)!=(n&1))
                ++nxt;
            while(Map[i][now])
                ++now;
            vis[nxt]=1;
            if(nxt==now)
                continue;
            Invert({i,nxt,now});
        }
        return;
    }
    int now=0;
    for(int i=1;i<=n;i++)
    {
        int x=n-1-deg[i];
        if(x>k-1)
            now+=x&1;
        else
            now+=min(x,k-1-x);
    }
    for(int i=0;i<m;i++)
        Map[u[i]][v[i]]=Map[v[i]][u[i]]=1;
    ans.clear();
    auto Now=ans;
    int tot=0,Ans=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<i;j++)
            tot+=Map[i][j];
    Ans=max(tot,n*(n-1)/2-now/2);
    if((Ans&1)!=(tot&1)&&!(k*(k-1)/2&1))
        ++Ans;
    for(int i=1;i<=n;i++)
        vis[i]=0;
    for(int t=0;t*k*k<=1e8;t++)
    {
        vector<int>vec(k);
        for(int&i:vec)
        {
            i=rnd()%n+1;
            while(vis[i])
                i=rnd()%n+1;
            vis[i]=1;
        }
        for(int i:vec)
            vis[i]=0;
        int Tot=tot;
        for(int i=0;i<vec.size();i++)
            for(int j=0;j<i;j++)
                Tot+=(Map[vec[i]][vec[j]]?-1:1);
        if(Tot>tot||rnd()%get(tot-Tot)<1)
        {
            tot=Tot;
            for(int i=0;i<vec.size();i++)
                for(int j=0;j<i;j++)
                    Map[vec[i]][vec[j]]^=1,
                    Map[vec[j]][vec[i]]^=1;
            Now.push_back(vec);
            if((Tot>Ans||(Tot==Ans&&!ans.size()))&&Now.size()<=p)
                ans=Now;
        }
        Ans=max(Ans,tot);
    }
    report(Ans);
    for(auto vec:ans)
        invert(vec);
}