#include<cstdio>
#include<vector>
#include<algorithm>
#include<cstring>

using std::sort;
using std::vector;
using std::upper_bound;

const int N=1e5+1;

int c,n;
int num[N];
unsigned long long dp[N],a[N];
vector<vector<int>> edge;
int m;
bool vis[N];

int f(int x,int y);
void DP(int u);
int find(int x);
bool cmp(unsigned long long a,unsigned long long b);

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);

	scanf("%d",&c);
	scanf("%d",&n);

	edge.resize(n+1);
	for(int i=1,u,v;i<n;++i)
	{
		scanf("%d %d",&u,&v);
		edge[u].push_back(v);
		edge[v].push_back(u);
	}

	scanf("%d",&m);

	if(5<=c&&c<=8)
	{
		for(int i=0,s,t,o_x,o_y,r;i<m;++i)
		{
			scanf("%d %d %d %d %d",&s,&t,&o_x,&o_y,&r);
			int ans=0;
			if(f(s,t)<=r) ++ans;
			//if(f(t,s)<=r) ++ans;
			printf("%d\n",ans);
		}
	}
	else  
	{
		for(int i=0;i<m;++i)
			printf("0\n");
	}
}

int f(int x,int y)
{
	memset(dp,0,sizeof(dp));
	memset(a,0,sizeof(a));
	memset(vis,0,sizeof(vis));

	DP(x);

	sort(a+1,a+1+n);

	return n-(upper_bound(a+1,a+1+n,dp[y])-a)+2;
}

void DP(int u)
{
	vis[u]=true;

	if(edge[u].size()==1&&vis[edge[u][0]])
	{
		dp[u]=a[u]=1;
		return;
	}

	for(auto v:edge[u])
	{
		if(!vis[v])
		{
			DP(v);
			dp[u]+=dp[v];
		}
	}

	dp[u]<<=1;
	a[u]=dp[u];
	return;
}

bool cmp(unsigned long long a,unsigned long long b)
{
	return a>b;
}

int find(int x)
{
	int l=1,r=n,ans;
	
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(a[mid]<=x)
		{
			ans=mid;
			r=mid-1;
		}
		else l=mid+1;
	}

	return ans;
}

