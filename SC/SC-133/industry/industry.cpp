#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
vector<int> v[N];
int ans[N];
struct node
{
	vector<node> ve;
};
void dfs(int x,int fa)
{
	for(int i=0;i<v[x].size();i++)
	{
		if(v[x][i]!=fa)
		{
			ans[v[x][i]]=ans[x]+1;
			dfs(v[x][i],x);
		}
	}
}
int cx[N];
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	int n;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int a,b;
		scanf("%d%d",&a,&b);
		v[a].push_back(b);
		v[b].push_back(a);
		cx[a]++;
		cx[b]++;
	}
	int x=0;
	for(int i=1;i<=n;i++)
		
	{
		if(cx[i]==n-1)x=i;
	}
	int m;
	scanf("%d",&m);
	while(m--)
	{
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(r==1)
		{
			if(ox==0 and oy==0)
			{
				printf("%d\n",(s==t?1:0));
				continue;
			}
			if(ox+oy==1)
			{
				printf("1\n");
				continue;
			}
			dfs(s,-1);
			printf("%d\n",ans[t]);
		}
	}
	return 0;
}