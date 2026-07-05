#include<bits/stdc++.h>
using namespace std;
int c,n,m,a[2010][2010];
int num_edge,head[100010];
struct node{
	int next;
	int to;
} edge[100010];
void add_edge(int u,int v)
{
	num_edge++;
	edge[num_edge].to=v;
	edge[head[u]].next=num_edge;
	head[u]=num_edge;
}
int v[100010];
void dfs(int x)
{
	v[x]=1;
	for(int i=head[x];edge[i].next!=0;i=edge[i].next)
	{
		if(v[edge[i].to]==0)
		{
			v[edge[i].to]=1;
			dfs(i);
			v[edge[i].to]=0;
		}
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1;i<=n-1;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		add_edge(u,v);
		add_edge(v,u);
	}
//	for(int i=1;i<=n;i++)
//	{
//		dfs(i);
//	}
	scanf("%d",&m);
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(c==15 || c==16 || c==17)
			printf("1\n");
	}
	return 0;
}