#include<iostream>
#include<algorithm>
#include<vector>
#include<algorithm>
using namespace std;
struct node
{
	int s,id;
};
int c,n,q;
vector<int> nums[100005];
int s[100005];
int h[2005],anc[2005][5];
node a[2005][2005];
int v[2005][2005];
vector<int> x;
bool cmp(node x,node y)
{
	return x.s>y.s;
}
void dfs(int now,int from)
{
	for(int i=0;i<nums[now].size();i++)
	{
		int nxt=nums[now][i];
		if(nxt==from)
		{
			continue;
		}
		h[nxt]=h[now]+1;
		dfs(nxt,now);
		anc[nxt][0]=now;
	}
}
void lca(int a,int b)
{
	int total=0;
	if(h[b]>h[a])
	{
		swap(a,b);
	}
	int cha=h[a]-h[b];
	for(int i=1;i<=cha;i++)
	{
		x.push_back(a);
		a=anc[a][0];
	}
	if(a==b)
	{
		x.push_back(a);
		return ;
	}
	while(a!=b)
	{
		x.push_back(a);
		x.push_back(b);
		a=anc[a][0];
		b=anc[b][0];
	}
	x.push_back(a);
}
void dfs1(int now,int from)
{
	s[now]=1;
	for(int i=0;i<nums[now].size();i++)
	{
		int nxt=nums[now][i];
		if(nxt==from)
		{
			continue;
		}
		dfs1(nxt,now);
		s[now]+=s[nxt];
	}
}
void dfs2(int now,int from)
{
	for(int i=1;i<=n;i++)
	{
		a[now][i].id=i;
		if(i==now)
		{
			a[now][i].s=s[now];
			continue;
		}
		if(i==from)
		{
			a[now][i].s=n-s[from];
			continue;
		}
		a[now][i].s=a[from][i].s;
	}
	for(int i=0;i<nums[now].size();i++)
	{
		int nxt=nums[now][i];
		if(nxt==from)
		{
			continue;
		}
		swap(s[now],s[nxt]);
		dfs2(nxt,now);
		swap(s[now],s[nxt]);
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		nums[u].push_back(v);
		nums[v].push_back(u);
	}
	h[1]=1;
	dfs(1,0);
	dfs1(1,0);
	for(int i=1;i<=n;i++)
	{
		a[0][i].s=s[i];
	}
	dfs2(1,0);
	for(int i=1;i<=n;i++)
	{
		sort(a[i]+1,a[i]+n+1,cmp);
		int cnt=0;
		for(int j=1;j<=n;j++)
		{
			if(a[i][j].s!=a[i][j-1].s)
			{
				cnt++;
			}
			v[i][a[i][j].id]=cnt;
		}
	}
	cin>>q;
	while(q--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ox||oy)
		{
			x.clear();
		}
		if(!ox&&!oy)
		{
			if(v[s][t]<=r)
			{
				cout<<1<<endl;
				continue;
			}
			cout<<0<<endl;
		}
		else if(!ox&&oy)
		{
			lca(s,t);
			int cnt=0;
			for(int i=0;i<x.size();i++)
			{
				if(v[s][x[i]]<=r)
				{
					cnt++;
				}
			}
			cout<<cnt<<endl;
		}
		else if(ox&&!oy)
		{
			lca(s,t);
			int cnt=0;
			for(int i=0;i<x.size();i++)
			{
				if(v[x[i]][t]<=r)
				{
					cnt++;
				}
			}
			cout<<cnt<<endl;
		}
		else
		{
			lca(s,t);
			int cnt=0;
			for(int i=0;i<x.size();i++)
			{
				for(int j=0;j<x.size();j++)
				{
					if(v[x[i]][x[j]]<=r)
					{
						cnt++;
					}	
				}
			}
			cout<<cnt<<endl;
		}
	}
	return 0;
}
/*
*/
