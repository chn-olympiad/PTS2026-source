#include<bits/stdc++.h>
using namespace std;
vector<int>v[100005];
int dep[100005],f[100005][25],d[100005],rt;
void dfs(int x,int fa)
{
	dep[x]=dep[fa]+1;
	f[x][0]=fa;
	for(int i=1;i<=20;i++) f[x][i]=f[f[x][i-1]][i-1];
	for(auto i:v[x])
	{
		if(i!=fa)
		{
			dfs(i,x);
		}
	}
}
int lca(int x,int y)
{
	if(dep[x]<dep[y])
	{
		swap(x,y);
	}
	for(int i=20;i>=0;i--)
	{
		if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	}
	if(x==y) return x;
	for(int i=20;i>=0;i--)
	{
		if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	}
	return f[x][0];
}
int chk(int st,int ed,int r)
{
	if(st==ed)
	{
		return 1;
	}
	if(st==rt||ed==rt)
	{
		if(r>=2) return 2;
		else return 1;
	}
	else
	{
		if(r==1) return 1;
		else if(r==2) return 2;
		else return 3;
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int op;
	cin>>op;
	int n;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int x,y;
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
		d[x]++;
		d[y]++;
	}
	dfs(1,0);
	int t;
	cin>>t;
	if(op==2)
	{
		while(t--)
		{
			int st,ed,ox,oy,r;
			cin>>st>>ed>>ox>>oy>>r;
			if(!ox&&!oy)
			{
				if(st==ed)
				{
					cout<<1<<'\n';
				}
				else cout<<0<<'\n';
			}
			else if(ox&&!oy)
			{
				cout<<1<<'\n';
			}
			else if(!ox&&oy)
			{
				cout<<1<<'\n';
			}
			else cout<<dep[st]+dep[ed]-2*dep[lca(st,ed)]+1<<'\n';
		}
		return 0;
	}
	if(op==1)
	{
		for(int i=1;i<=n;i++)
		{
			if(d[i]!=1)
			{
				rt=i;
				break;
			}
		}
		while(t--)
		{
			int st,ed,ox,oy,r;
			cin>>st>>ed>>ox>>oy>>r;
			if(!ox&&!oy)
			{
				if(st==ed||((st==rt||ed==rt)&&r>=2)||r>=3)
				{
					cout<<1<<'\n';
				}
				else cout<<0<<'\n';
			}
			else if(ox&&!oy)
			{
				if(st==ed)
				{
					cout<<1<<'\n';
					continue;
				}
				if(st==rt||ed==rt)
				{
					if(r>=2) cout<<2<<'\n';
					else cout<<1<<'\n';
				}
				else
				{
					if(r==1) cout<<1<<'\n';
					else if(r==2) cout<<2<<'\n';
					else cout<<3<<'\n';
				}
			}
			else if(!ox&&oy)
			{
				cout<<chk(st,ed,r)<<'\n';
			}
			else
			{
				if(st==ed) cout<<1<<'\n';
				else if(st==rt||ed==rt)
				{
					if(r==1)
					cout<<2<<'\n';
					else cout<<4<<'\n';
				}
				else
				{
					if(r==1) cout<<3<<'\n';
					else if(r==2) cout<<7<<'\n';
					else cout<<9<<'\n';
				}
			}
		}
	}
	return 0;
}
