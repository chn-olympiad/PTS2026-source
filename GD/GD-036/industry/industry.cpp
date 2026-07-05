#include<cstdio>
#include<iostream>
#include<algorithm>
using namespace std;
const int N=1e6+10,M=19;
int id,n,q,du[N],b[N],s1[N],len,dep[N],f[N][M];
int e[N],last[N],nxt[N],em;
int d[N],tot,w[N],rk[N],ff[N],d1[N],d2[N],tot1,tot2;
bool bz[N];
void in(int x,int y)
{
    e[++em]=y;
    nxt[em]=last[x];
    last[x]=em;
}
int lca(int x,int y)
{
    if(dep[x]<dep[y]) swap(x,y);
    for(int sum=dep[x]-dep[y],i=0;i<M;i++) if(sum&(1<<i)) x=f[x][i];
    for(int i=M-1;i>=0;i--) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
    if(x!=y) x=f[x][0];
    return x;
}
int dist(int x,int y){return dep[x]+dep[y]-2*dep[lca(x,y)];}
void dfs(int x,int fa)
{
    f[x][0]=fa;
    for(int i=1;i<M;i++) f[x][i]=f[f[x][i-1]][i-1];
    for(int k=last[x];k;k=nxt[k])
    {
        if(e[k]!=fa) dep[e[k]]=dep[x]+1,dfs(e[k],x);
    }
}
void dfs1(int x,int fa)
{
    ff[x]=fa;
    for(int k=last[x];k;k=nxt[k])
    {
        if(e[k]!=fa) du[x]++,dfs1(e[k],x);
    }
}
int cmp(int x,int y)
{
    tot1=tot2=0;
    for(int i=last[x];i;i=nxt[i]) if(e[i]!=ff[x]) d1[++tot1]=rk[e[i]];
    for(int i=last[y];i;i=nxt[i]) if(e[i]!=ff[y]) d2[++tot2]=rk[e[i]];
    sort(d1+1,d1+tot1+1),sort(d2+1,d2+tot2+1);
    for(int i=1;i<=min(tot1,tot2);i++)
    {
        if(d1[i]<d2[i]) return 1;
        if(d1[i]>d2[i]) return 0;
    }
    if(tot1==tot2) return 2;
    return tot1<tot2;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
    scanf("%d%d",&id,&n);
    if(id==1)
    {
        for(int i=1;i<n;i++)
        {
            int xx,yy;
            scanf("%d%d",&xx,&yy);
            du[xx]++,du[yy]++;
        }
        int rt=0;
        for(int i=1;i<=n;i++) if(du[i]>1) rt=i;
        scanf("%d",&q);
        for(int i=1;i<=q;i++)
        {
            int s,t,os,ot,r,ans=0;
            scanf("%d%d%d%d%d",&s,&t,&os,&ot,&r);
            if(s==t) len=1,b[1]=s;
            else if(s==rt||t==rt) len=2,b[1]=s,b[2]=t;
            else len=3,b[1]=s,b[2]=rt,b[3]=t;
            for(int x=1;x<=(os==0?1:len);x++)
            {
                for(int y=(ot==0?len:1);y<=len;y++)
                {
                    int sum;
                    if(b[x]==rt) sum=(b[y]==rt?1:2);
                    else sum=(b[y]==b[x]?1:(b[y]==rt?2:3));
                    ans+=(sum<=r);
                }
            }
            printf("%d\n",ans);
        }
        return 0;
    }
    if(id==2)
    {
        for(int i=1;i<n;i++)
        {
            int xx,yy;
            scanf("%d%d",&xx,&yy);
            in(xx,yy),in(yy,xx);
        }
        dfs(1,1);
        scanf("%d",&q);
        for(int i=1;i<=q;i++)
        {
            int s,t,os,ot,r;
            scanf("%d%d%d%d%d",&s,&t,&os,&ot,&r);
            if(!os&&!ot) printf("%d\n",(s==t));
            else if(os&&ot) printf("%d\n",dist(s,t)+1);
            else printf("1\n");
        }
        return 0;
    }
    for(int i=1;i<n;i++)
    {
        int xx,yy;
        scanf("%d%d",&xx,&yy);
        in(xx,yy),in(yy,xx);
    }
    scanf("%d",&q);
    for(int i=1;i<=q;i++)
    {
        int s,t,os,ot,r;
        scanf("%d%d%d%d%d",&s,&t,&os,&ot,&r);
        tot=0;
        for(int j=1;j<=n;j++) du[j]=0,bz[j]=0,rk[j]=0;
        dfs1(s,s),ff[s]=0;
        tot=0;
        for(int j=1;j<=n;j++) if(!du[j]) d[++tot]=j;
        for(int j=1;j<=n;j++)
        {
            int u=d[j],v=ff[u];
            if(v)
			{
				du[v]--;
	            if(!du[v])
	            {
	                d[++tot]=v;
	                int s2=0;
	                for(int l=1;l<tot;l++)
						if(cmp(d[l],v)==1)
							s2++;
	                for(int l=1;l<tot;l++) if(rk[d[l]]>=s2&&cmp(d[l],v)!=2) rk[d[l]]++;
	                rk[v]=s2;
	            }
			}
        }
        int ans=1;
        for(int i=1;i<=n;i++) if(rk[i]>rk[t]) ans++;
        printf("%d\n",ans<=r);
    }
}
