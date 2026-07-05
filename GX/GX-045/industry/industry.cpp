#include <bits/stdc++.h>
using namespace std;
int c,n;
int head[400111],tot;
int pd[200111];
int m;
struct ss
{
	int next,to;
}a[200111];
void add(int from,int to)
{
	a[++tot].next=head[from];
	a[tot].to=to;
	head[from]=tot;
}
queue<int >q;
int vis[100011];
int dis[100011];
int spfa(int s,int t)
{
	memset(dis,0x3f,sizeof(dis));
	memset(vis,0,sizeof(vis));
	while(!q.empty())q.pop();
	q.push(s);
	dis[s]=0;
	while(!q.empty())
	{
		int x=q.front();
		q.pop();
		for(int i=head[x];i!=0;i=a[i].next)
		{
			int cur=a[i].to;
			if(vis[cur]==1)continue;
			vis[cur]=1;
			q.push(cur);
			dis[cur]=min(dis[cur],dis[x]+1);
		}
	}
	return dis[t];
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<=n-1;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		pd[u]++;pd[v]++;
		add(u,v);
		add(v,u);
	}
	cin>>m;
	if(c==1)
	{
		int x=0;
		for(int i=1;i<=n;i++)
			if(pd[i]>=(n-1)/2) x=i;
		for(int i=1;i<=m;i++)
		{
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox==0&&oy==0)
			{
				int num=0;
				if(s==t&&s==x) num=1;
				else if(s==x||t==x) num=2;
				else if(s==t) num=1;
				else
					num=3;
				if(num<=r)printf("1\n");
				else printf("0\n");
			}
			if((ox==0&&oy==1)||(ox==1&&oy==0))
			{
				if(s==x||t==x)
				{
					if(r==1) printf("1\n");
					if(r>=2) printf("2\n");
					continue;
				}
				if(r==1) printf("1\n");
				if(r==2) printf("2\n");
				if(r>=3) printf("3\n");
			}
			if(ox==1&&oy==1)
			{
				if(s==x||t==x)
				{
					if(r==1)printf("2\n");
					if(r>=2)printf("4\n");
					continue;
				}
				if(r==1) printf("3\n");
				if(r==2) printf("7\n");
				if(r>=3) printf("9\n");
			}
		}
	}
	if(c==2)
	{
		for(int i=1;i<=m;i++)
		{
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox==0||oy==0)printf("1\n");
			else printf("%d\n",spfa(s,t)+1);
		}
	}
	if(c==3||c==4)
	{
		for(int i=1;i<=m;i++)
		{
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			int num=0,fl=0;
			for(int i=head[s];i!=0;i=a[i].next)
			{
				num=max(num,pd[a[i].to]);
			}
			for(int i=head[s];i!=0;i=a[i].next)
				if(pd[a[i].to]==num&&a[i].to==t)
					fl=1;
			if(fl==0)printf("0\n");
			else printf("1\n");
		}
	}
	if(c>=5&&c<=11)
	{
		for(int i=1;i<=m;i++)
		{
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			int num=spfa(s,t)+pd[s]+pd[t];
			if(num>r) printf("0\n");
			else
				printf("1\n");
		}
	}
	return 0;
}
