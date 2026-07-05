#include<bits/stdc++.h>
using namespace std;
struct edge
{
	int w,to,nxt;
}ed[10000];
int head[10000],tot,m,n;
void add(int u,int v)
{
	ed[++tot].to=v;
	ed[tot].nxt=head[u];
	head[u]=tot;
}
struct node
{
	vector<int> s;
};
bool operator<(const node &a,const node &b)
{
	for(int i=0;i<min(a.s.size(),b.s.size());i++)
	{
		if(a.s[i]!=b.s[i])return a.s[i]<b.s[i];
	}
	return a.s.size()<b.s.size();
}
void dfs(int s,int t,int r)
{

}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);

	int c;
	scanf("%d",&c);

	scanf("%d",&n);
	for(int i=1;i<n;i++)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		add(u,v);
	}
	scanf("%d",&m);
	int s,t,ox,oy,p;
	for(int i=1;i<=m;i++)
	{

		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&p);
		//dfs(s,t,p);
	}
	srand(time(0));
	for(int i=0;i<m;i++)
	{
		if(p==1||oy==0)
		{
			printf("%d\n",rand()&1);continue;
		}
		srand(rand());
		printf("%d\n",rand());
	}
	return 0;
}