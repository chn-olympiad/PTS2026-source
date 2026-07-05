#include<bits/stdc++.h>
using namespace std;
int n,c,l,h[200000],b[200000],ans=0,f[200000][50],lg[200000],sd[200000];
struct bs{
    int t,n;
}e[200000];
void cr(int x,int y)
{
    e[++l].t=y;
    e[l].n=h[x];
    h[x]=l;
}
void dfs(int x,int fa)
{
    sd[x]=sd[fa]+1;
    f[x][0]=fa;
    for(int i=1;i<=lg[sd[x]];i++)
      f[x][i]=f[f[x][i-1]][i-1];
    for(int i=h[x];i;i=e[i].n)
      if(e[i].t!=fa)
        dfs(e[i].t,x);
}
int lca(int x,int y)
{
    if(sd[x]<sd[y])
      swap(x,y);
    while(sd[x]>sd[y])
      x=f[x][lg[sd[x]-sd[y]]];
    if(x==y)
      return x;
    for(int i=lg[sd[x]];i>=0;i--)
      if(f[x][i]!=f[y][i])
      {
        x=f[x][i];
        y=f[y][i];
      }
    return f[x][0];
}
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>n;
    int x,y,tp,t,opx,opy,r;
    for(int i=1;i<n;i++)
    {
        cin>>x>>y;
        cr(x,y);
        cr(y,x);
        if(c==1)
        {
            b[x]++,b[y]++;
            if(b[x]==n-1)
              tp=x;
            if(b[y]==n-1)
              tp=y;
        }
        lg[i]=lg[i-1]+((1<<lg[i-1])==i);
        lg[i-1]--;
    }
    lg[n]=lg[n-1]+((1<<lg[n-1])==n);
    lg[n]--;lg[n-1]--;
    dfs(1,1);
    cin>>t;
    while(t)
    {
        t--;ans=0;
        cin>>x>>y>>opx>>opy>>r;
        if(c==1)
        {
            int zx[4],zy[4],xl,yl;l=1;
            if(x!=tp&&y!=tp&&x!=y)
            {
                zx[1]=x;zy[1]=y;
                zx[2]=zy[2]=tp;
                zx[3]=y;zy[3]=x;
                l=3;
            }
            else
              if(x==y)
                zx[1]=zy[1]=x;
              else
              {
                zx[1]=x;zy[1]=y;
                zy[2]=x;zx[2]=y;
                l=2;
              }
            xl=yl=l;
            if(!opx)
              xl=1;
            if(!opy)
              yl=1;
            for(int i=1;i<=xl;i++)
              for(int j=1;j<=yl;j++)
                if((zx[i]==zy[j]&&r>=1)||(zx[i]!=tp&&zx[j]!=tp&&r>=3)||((zx[i]==tp||zy[j]==tp)&&r>=2))
                  ans++;
        }
        if(c==2)
        {
          if(opx==0&&opy==0)
          {
            if(x==y)
              ans=1;
          }
          else
            if(opx==1&&opy==1)
              ans=sd[x]+sd[y]-2*sd[lca(x,y)]+1;
            else
              ans=1;
        }
        cout<<ans<<endl;
    }

    return 0;
}
