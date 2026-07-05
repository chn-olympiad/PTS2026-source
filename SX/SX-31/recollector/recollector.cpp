#include<bits/stdc++.h>
using namespace std;
#define MOD 998244353
struct node
{
	int to,nxt;
}ed[15000];
int head[5500],tot,n;
void add(int u,int v)
{
	ed[++tot].to=v;
	ed[tot].nxt=head[u];
	head[u]=tot;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);

	int c,t;
	scanf("%d%d",&c,&t);
	srand(time(0));
	while(t--)
	{
		scanf("%d",&n);
		int u,v;
		for(int i=1;i<n;i++)
		{
			scanf("%d%d",&u,&v);
			add(u,v);
		}
		srand(rand());
		printf("%d\n",(rand()*rand())%MOD);
	}
	return 0;
}