#include<cstdio>
#include<iostream>
#include<cstring>
#include<algorithm>
#include<string>
#include<cmath>
#include<queue>
#include<map>
using namespace std;
int c,T;
int n,m;
int u[1000100],v[1000100];
int sum;
int s,t,id1,id2,r;
int dep[1000100];
int a[1001][1001];
int vis1[1000100],vis2[1000100];
struct nx
{
    int nxt,to;
}e[1000100];
int cnt1,cnt2;
int cnt,head[1000010],vis[1000100];
void add(int u,int v)
{
    e[++cnt].to=v;
    e[cnt].nxt=head[u];
    head[u]=cnt;
}
void dfs(int k,int sum)
{
    dep[k]=sum;
    vis[k]=1; 
    for (int i=head[k];i;i=e[i].nxt)
    {
        int v=e[i].to;
        if (vis[v]==0)
        {
          dfs(v,sum+1);
        }
    }
}
void dfs1(int u,int v,int flag)
{
    if (sum==1) return ;
    vis[u]=1;
    for (int i=head[u];i;i=e[i].nxt)
    {
        int nw=e[i].to;
        if (vis[nw]==0)
        {
          if (flag==1)
            vis1[++cnt1]=nw;
          else vis2[++cnt2]=nw;
          if (nw==v)
          {  
            sum=1;
            return ;
          }
          dfs1(nw,v,flag);
        }
    }    

}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
    cin>>c>>n;
    for (int i=1;i<=n-1;i++)
    {
        scanf("%d%d",&u[i],&v[i]);
        add(u[i],v[i]);
        add(v[i],u[i]);
    }
    cin>>m;
    if(c!=1)
    {
    for (int i=1;i<=n;i++)
    {
        memset(dep,0,sizeof(dep));
        memset(vis,0,sizeof(vis));
        dfs(i,1);
        for (int j=1;j<=n;j++)
           a[i][j]=dep[j];
    }
    for (int i=1;i<=m;i++)
    {
        scanf("%d%d%d%d%d",&s,&t,&id1,&id2,&r);
        int ans=0;
        memset(vis1,0,sizeof(vis1));
        memset(vis2,0,sizeof(vis2));
        cnt1=0,cnt2=0;
        if (id1==1)
        {
            sum=0;
            memset(vis,0,sizeof(vis));
            dfs1(s,t,1);
        }
        else
           vis1[++cnt1]=s;
        if (id2==1)
        {
            sum=0;
            memset(vis,0,sizeof(vis));
            dfs1(t,s,2);
        }
        else 
            vis2[++cnt2]=t;
        for (int i=1;i<=cnt1;i++)
            for (int j=1;j<=cnt2;j++)
               if (a[vis1[i]][vis2[j]]<=r)
                 ans++;
        cout<<ans<<endl;
    }
    }
    else 
    {
        int flag=0;
        if (u[1]==v[1] || u[1]==v[2]) flag=u[1];
        else flag=u[2];
        for (int ii=1;ii<=m;ii++)
        {
           int ans=0;
           for (int j=1;j<=4;j++)
             vis1[j]=vis2[j]=0;
           cnt1=0,cnt2=0;
           scanf("%d%d%d%d%d",&s,&t,&id1,&id2,&r);
           if (id1==0) vis1[++cnt1]=s;
           else 
           {
              vis1[++cnt1]=s,vis1[++cnt1]=t;
              if (s!=flag && t!=flag)
                vis1[++cnt1]=flag;
           }
           if (id2==0) vis2[++cnt2]=t;
           else 
           {
              vis2[++cnt2]=s,vis2[++cnt2]=t;
              if (s!=flag && t!=flag)
                vis2[++cnt2]=flag;
           }
           for (int i=1;i<=cnt1;i++)
            for (int j=1;j<=cnt2;j++)
            {
               int ra=0;
               int l1=vis1[i],r1=vis2[j]; 
               if (l1==r1) ra=1;
               else if (l1==flag || r1==flag) ra=2;
               else ra=3;
               if (ra<=r) ans++; 
            }
            cout<<ans<<endl;
        }
    } 
	return 0;
}