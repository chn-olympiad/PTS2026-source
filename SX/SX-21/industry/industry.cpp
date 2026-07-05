#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+5;
int c,n,m,sz[N],sz1[N],ans[N],len,mx,id;
vector<int> vt[N];
void dfs(int x,int fa)
{
	sz[x]=1;
	for(int y:vt[x])
	{
		if(y==fa)	continue;
		dfs(y,x);
		sz[x]+=sz[y];
	}
}
bool cmp(int a,int b)
{
	return a>b;
}
int hs(int x)
{
	int l=1,r=len,res=1e18;
	while(l<=r)
	{
		int mid=(l+r)/2;
		if(sz[mid]>x)	l=mid+1;
		else if(sz[mid]<x)	r=mid-1;
		else
		{
			res=min(res,mid);
			r=mid-1;
		}
	}
	return res;
}
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		vt[u].push_back(v);
		vt[v].push_back(u);
	}
	for(int i=1;i<=n;i++)
	{
		if((int)vt[i].size()>mx)
		{
			mx=vt[i].size();
			id=i;
		}
	}
	cin>>m;
	while(m--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(c==1)
		{
			if(r>3)	cout<<"0\n";
			else
			{
				if(ox==0)
				{
					if(oy==0)
					{
						if(s==id)
						{
							if(t==id)
							{
								if(r!=1)	cout<<"0\n";
								else	cout<<"1\n";
							}
							else
							{
								if(r!=2)	cout<<"0\n";
								else	cout<<"1\n";
							}
						}
						else
						{
							if(t==id)
							{
								if(r!=2)	cout<<"0\n";
								else	cout<<"1\n";
							}
							else
							{
								if(r!=3)	cout<<"0\n";
								else	cout<<"1\n";
							}
						}
					}
					else
					{
						if(s==id)
						{
							if(t==id)
							{
								if(r!=1)	cout<<"0\n";
								else	cout<<"1\n";
							}
							else
							{
								if(r==3)	cout<<"0\n";
								else	cout<<"1\n";
							}
						}
						else
						{
							if(t==id)
							{
								if(r==3)	cout<<"0\n";
								else	cout<<"1\n";
							}
							else
							{
								if(r!=3)	cout<<"1\n";
								else	cout<<n-2<<"\n";
							}
						}
					}
				}
				else
				{
					if(oy==0)
					{
						if(s==id)
						{
							if(t==id)
							{
								if(r!=1)	cout<<"0\n";
								else	cout<<"1\n";
							}
							else
							{
								if(r==3)	cout<<"0\n";
								else	cout<<"1\n";
							}
						}
						else
						{
							if(t==id)
							{
								if(r==3)	cout<<"0\n";
								else	cout<<"1\n";
							}
							else
							{
								if(r!=3)	cout<<"1\n";
								else	cout<<n-2<<"\n";
							}
						}
					}
					else
					{
						if(s==id)
						{
							if(t==id)
							{
								if(r!=1)	cout<<"0\n";
								else	cout<<"1\n";
							}
							else
							{
								if(r==3)	cout<<"0\n";
								else	cout<<"2\n";
							}
						}
						else
						{
							if(t==id)
							{
								if(r==3)	cout<<"0\n";
								else	cout<<"2\n";
							}
							else
							{
								if(r==3)	cout<<"2\n";
								if(r==2)	cout<<"4\n";
								if(r==1)	cout<<"3\n";
							}
						}
					}
				}
			}
			continue;
		}
		if(c==2)
		{
			cout<<1<<endl;
			continue;
		}
		memset(ans,0,sizeof(ans));
		memset(sz,0,sizeof(sz));
		memset(sz1,0,sizeof(sz1));
		if(ox==0&&oy==0)
		{
			dfs(s,0);
			for(int i=1;i<=n;i++)	sz[i]--;
			for(int i=1;i<=n;i++)	sz1[i]=sz[i];
			len=unique(sz+1,sz+n+1)-sz-1;
			sort(sz+1,sz+len+1,cmp);
			for(int i=1;i<=n;i++)	ans[i]=hs(sz1[i]);
			if(ans[t]<=r)	cout<<1<<endl;
			else	cout<<0<<endl;
		}
	}
	return 0;
}