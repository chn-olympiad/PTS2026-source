#include<cstdio>
#include<algorithm>
#include<cmath>
using namespace std;
const int N=1e5+2,L=2e3+2;
int C,n,m,h[N],cnt,f[N][22],siz[N],rd[N];
int num1[10],num2[10],l1,l2;
int sum[L][L],qz[N];
int ans,rt,dep[N],lg;
struct Edge
{
	int nxt,to;
}e[N<<1];
void add(int u,int v)
{
	e[++cnt].to=v;
	e[cnt].nxt=h[u];
	h[u]=cnt;
}
void dfs(int u,int fat)
{
	siz[u]=1;
	for(int i=h[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==fat) continue;
		dfs(v,u);
		siz[u]+=siz[v];
	}
	qz[siz[u]]++;
}
void wk()
{
	for(int x=1;x<=n;x++)
	{
		for(int i=1;i<=n;i++)
			qz[i]=0;
		dfs(x,0);
//		printf("%d\n\n",x);
//		for(int i=1;i<=n;i++)
//		{
//			printf("%d\n",i);
//			for(int j=1;j<=ln[i];j++)
//				printf("%d ",a[i][j]);
//			printf("\n");
//		}
//		printf("\n\n\n");
		for(int i=1;i<=n;i++)
			qz[i]+=qz[i-1];
		for(int y=1;y<=n;y++)
		{
			sum[x][y]=n-qz[siz[y]];
		}
	}
}
int pd(int x,int y)
{
	if(x==rt)
	{
		if(y==rt) return 1;
		else return 2;
	}
	else
	{
		if(y==x) return 1;
		else 
		{
			if(y==rt) return 2;
			else return 3;
		}
	}
}
void fnd(int u,int fa)
{
	f[u][0]=fa;
	dep[u]=dep[fa]+1;
	for(int i=h[u];i;i=e[i].nxt)
	{
		int v=e[i].to;
		if(v==fa) continue;
		fnd(v,u);
	}
}
void calc(int x,int y)
{
	if(dep[x]<dep[y]) swap(x,y);
	int lstx=x,lsty=y;
	for(int i=lg;i>=0;i--)
		if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	if(x==y)
	{
		ans=dep[lstx]-dep[lsty]+1;
		return;
	}
	for(int i=lg;i>=0;i--)
	{
		if(f[x][i]!=f[y][i])
		{
			x=f[x][i];
			y=f[y][i];
		}
	}
	x=f[x][0];
	ans=dep[lstx]-dep[x]+1+dep[lsty]-dep[x];
	return;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&C,&n);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		add(u,v);
		add(v,u);
		rd[u]++,rd[v]++;
	}
	if(n<=2000)
	{
		wk();
		scanf("%d",&m);
		int s,t,ox,oy,r;
//		for(int i=1;i<=n;i++)
//		{
//			for(int j=1;j<=n;j++)
//				printf("%d %d   %d\n",i,j,sum[i][j]);
//		}
		for(int i=1;i<=m;i++)
		{
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(sum[s][t]+1<=r) printf("1\n");
			else printf("0\n");
		}
		return 0;
	}
	rt=0;
	for(int i=1;i<=n;i++)
	{
		if(rd[i]==n-1)
		{
			rt=i;
			break;
		}
	}
	if(rt)
	{
		scanf("%d",&m);
		int s,t,ox,oy,r;
		while(m--)
		{
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			l1=l2=0;
			if(s!=t)
			{
				if(ox==1)
				{
					if(s==rt||t==rt) num1[1]=s,num1[2]=t,l1=2;
					else num1[1]=s,num1[2]=rt,num1[3]=t,l1=3;
				}
				else
				{
					num1[1]=s,l1=1;
				}
			}
			else num1[1]=s,l1=1;
			if(s!=t)
			{
				if(oy==1)
				{
					if(s==rt||t==rt) num2[1]=s,num2[2]=t,l2=2;
					else num2[1]=s,num2[2]=rt,num2[3]=t,l2=3;
				}
				else
				{
					num2[1]=t,l2=1;
				}
			}
			else num2[1]=t,l2=1;
			ans=0;
			for(int i=1;i<=l1;i++)
			{
				for(int j=1;j<=l2;j++)
				{
					if(pd(num1[i],num2[j])<=r) ans++;
				}
			}
			printf("%d\n",ans);
		}
		return 0;
	}
	scanf("%d",&m);
	fnd(1,0);
	lg=log2(n);
	for(int j=1;j<=lg;j++)
		for(int i=1;i<=n;i++)
			f[i][j]=f[f[i][j-1]][j-1];
	while(m--)
	{
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(ox==0)
		{
			if(oy==0)
			{
				if(s==t) printf("1\n");
				else printf("0\n");
			}
			else printf("1\n");
		}
		else
		{
			if(oy==0) printf("1\n");
			else
			{
				ans=0;
				calc(s,t);
				printf("%d\n",ans);
			}
		}
	}
	return 0;
}
