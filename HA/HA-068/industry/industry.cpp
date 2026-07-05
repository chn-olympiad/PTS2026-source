#include<bits/stdc++.h>
#define ll long long
using namespace std;
int sum=0;
vector<int> a[2010];
int f[2010][2010];
int n;
vector<int> son[100010];

int cmp(int x,int y);
int cmpp(int x,int y)//-1ÎªÏàµÈ 
{
	for(int i=0;i<=1000000000;i++)
	{
		if(a[x].size()<=i)
		{
			if(a[y].size()<=i)return 2;
			else return 0;
		}
		if(a[y].size()<=i)return 1;
		if(cmp(a[x][i],a[y][i])==1)return 1;
		if(cmp(a[x][i],a[y][i])==0)return 0;
	}
}
bool cmp2(int x,int y)
{
	if(f[x][y]==-1)f[x][y]=cmpp(x,y);
	return f[x][y]==1;
}
int cmp(int x,int y)
{
	if(f[x][y]==-1)f[x][y]=cmpp(x,y);
	return f[x][y];
}
void dfs(int v,int fa)
{
	for(int u:son[v])
	{
		if(u==fa)continue;
		dfs(u,v);
		for(int x:a[u])a[v].push_back(x);
		a[v].push_back(u);
	}
	sort(a[v].begin(),a[v].end(),cmp2);
}
void work(int root,int x,int r)
{
	memset(f,-1,sizeof f);
	for(int i=1;i<=n;i++)a[i].clear();
	dfs(root,0);
	
	int rk=1;
	for(int i=1;i<=n;i++)
	{
		if(cmp2(i,x))rk++;
	}
	if(rk<=r)sum++;
}
int ss[10],tt[10];
int rtt;
void work2(int root,int x,int r)
{
	int rk;
	if(root==rtt)
	{
		if(x==rtt)rk=1;
		else rk=2;
	}
	else
	{
		if(x==root)rk=1;
		else if(x==rtt)rk=2;
		else rk=3;
	}
	if(rk<=r)sum++;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int c;
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int v,u;
		cin>>v>>u;
		son[v].push_back(u);
		son[u].push_back(v);
	}
	for(int i=1;i<=n;i++)if(son[i].size()==n-1)rtt=i;
	int m;cin>>m;
	while(m--)
	{
		int s,t,op1,op2,r;
		cin>>s>>t>>op1>>op2>>r;
		if(rtt)
		{
			if(s==t)
			{sum=0;
		work2(s,t,r);
		cout<<sum<<'\n';
				continue;
			}
			if(op1)
			{
				if(s==rtt||t==rtt)ss[1]=s,ss[2]=t,ss[3]=0;
				else ss[1]=s,ss[2]=t,ss[3]=rtt;
			}
			else ss[1]=s,ss[2]=0,ss[3]=0;
			if(op2)
			{
				if(s==rtt||t==rtt)tt[1]=s,tt[2]=t,tt[3]=0;
				else tt[1]=s,tt[2]=t,tt[3]=rtt;
			}
			else tt[1]=t,tt[2]=0,tt[3]=0;
			sum=0;
			for(int i=1;i<=3;i++)
			{
				for(int j=1;j<=3;j++)
				{
					if(ss[i]&&tt[j])work2(ss[i],tt[j],r);
				}
			}cout<<sum<<'\n';
			continue;
		}
		sum=0;
		work(s,t,r);
		cout<<sum<<'\n';
	} 
	return 0;
}

