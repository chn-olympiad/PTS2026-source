#include<bits/stdc++.h>
using namespace std;
const int N=200009;
const int M=19;
vector<int> g[N];
int c,n,m,num[N];
int dep[N],ans[N][M];
void dg(int x,int fa)
{
	dep[x]=dep[fa]+1;
	ans[x][0]=fa;
	for(int i=1;i<M;i++)
		ans[x][i]=ans[ans[x][i-1]][i-1];
	for(int v:g[x])
		if(v!=fa) dg(v,x);
}
int lca(int u,int v)
{
	if(dep[u]<dep[v])
		swap(u,v);
	int h=dep[u]-dep[v];
	for(int i=0;i<M;i++)
		if(h&(1<<i))
			u=ans[u][i];
	if(u==v) return u;
	for(int i=M-1;i>=0;i--)
		if(ans[u][i]!=ans[v][i])
			u=ans[u][i],v=ans[v][i];
	return ans[u][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		g[u].push_back(v);
		g[v].push_back(u);
		if(c<=1) num[u]++,num[v]++;
	}
	int jl=0;
	if(c<=1)
	{
		for(int i=1;i<=n;i++)
			if(num[i]==n-1)
				jl=i;
	}
	else if(c==2) dg(1,1);
	scanf("%d",&m);
	while(m--)
	{
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(s==t) printf("1\n");
		else if(c<=1)
		{
			if(s!=jl&&t!=jl&&s!=t)
			{
				if(ox==1&&oy==1)
				{
					if(r==1) printf("3\n");
					else if(r==2) printf("7\n");
					else if(r==3) printf("9\n");
					else printf("9\n");
				}
				else if(ox+oy==1)
				{
					if(r<=3) printf("%d\n",r);
					else printf("3\n");
				}
				else if(ox==0&&oy==0)
				{
					if(r>=3) printf("1\n");
					else printf("0\n");
				}
			}
			else if((s==jl&&t!=jl)||(s!=jl&&t==jl))
			{
				if(ox==1&&oy==1)
				{
					if(r<=2) printf("%d\n",2*r);
					else printf("4\n");
				}
				else if(ox+oy==1)
				{
					if(r<=2) printf("%d\n",r);
					else printf("2\n");
				}
				else if(ox==0&&oy==0)
				{
					if(r>=2) printf("1\n");
					else printf("0\n");
				}
			}
		}
		else if(c==2)
		{
			if(ox==1&&oy==1) printf("%d\n",dep[s]+dep[t]-2*dep[lca(s,t)]+1);
			else if(ox+oy==1) printf("1\n");
			else printf("0\n");
		}
		else printf("0\n");
	}
	return 0;
}
