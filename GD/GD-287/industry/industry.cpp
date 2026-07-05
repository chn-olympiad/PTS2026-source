#include<bits/stdc++.h>
using namespace std;
int cx[100005];
vector<int> s[2005];
vector<int> vec[2005];
int pm[100005];
bool cmp(vector<int> s1,vector<int> s2)
{
	for (int i=0;i<min((int)s1.size()-1,(int)s2.size()-1);i++)
	{
		if (s1[i]!=s2[i])
		{
			return s1[i]>s2[i];
		}
	}
	return s1.size()>s2.size(); 
}
bool cmp2(int s1,int s2)
{
	return s1>s2;
}
void dfs(int p,int fa)
{
	for (int i=0;i<s[p].size();i++)
	{
		if (s[p][i]!=fa)
		{
			dfs(s[p][i],p);
			for (int j=0;j<vec[s[p][i]].size();j++)
			{
				vec[p].push_back(vec[s[p][i]][j]+1);
			}
		}
	}
	if (vec[p].size()==0)
	{
		vec[p].push_back(1);
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	if (c==1)
	{
		int n;
		cin>>n;
		int x,y;
		for (int i=1;i<n;i++)
		{
			cin>>x>>y;
			cx[x]=cx[x]+1;
			cx[y]=cx[y]+1;
		}
		int jh;
		for (int i=1;i<=n;i++)
		{
			if (cx[i]==n-1)
			{
				jh=i;
				break;
			}
		}
		int q;
		cin>>q;
		for (int i=1;i<=q;i++)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			if (ox==0&&oy==0)
			{
				if (s==jh)
				{
					if (t==jh)
					{
						cout<<1<<endl;
					}
					else
					{
						if (r>=2)
						{
							cout<<1<<endl;
						}
						else
						{
							cout<<0<<endl;
						}
					}
				}
				else
				{
					if (t==s)
					{
						cout<<1<<endl;
					}
					else
					{
						if (t==jh)
						{
							if (r>=2)
							{
								cout<<1<<endl;
							}
							else
							{
								cout<<0<<endl;
							}
						}
						else
						{
							if (r>=3)
							{
								cout<<1<<endl;
							}
							else
							{
								cout<<0<<endl;
							}
						}
					}
				}
			}
			if (ox==1&&oy==0)
			{
				if (s==t)
				{
					cout<<1<<endl;
				}
				else
				{
					if (s==jh||t==jh)
					{
						int ans=1;
						if (r>=2)
						{
							ans=2;
						}
						cout<<ans<<endl;
					}
					else
					{
						cout<<min(r,3)<<endl;
					}
				}
			}
			if (ox==0&&oy==1)
			{
				if (s==jh)
				{
					if (t==s)
					{
						cout<<1<<endl;
					}
					else
					{
						cout<<min(r,2)<<endl;
					}
				}
				else
				{
					if (t==s)
					{
						cout<<1<<endl;
					}
					else
					{
						if (t==jh)
						{
							cout<<min(r,2)<<endl;
						}
						else
						{
							cout<<min(r,3)<<endl;
						}
					}
				}
			}
			if (ox==1&&oy==1)
			{
				if (r==1)
				{
					if (s==t)
					{
						cout<<1<<endl;
					}
					else
					{
						if (s==jh||t==jh)
						{
							cout<<2<<endl;
						}
						else
						{
							cout<<3<<endl;
						}
					}
				}
				else
				{
					if (r==2)
					{
						if (s==t)
						{
							cout<<1<<endl;
						}
						else
						{
							if (s==jh||t==jh)
							{
								cout<<4<<endl;
							}
							else
							{
								cout<<7<<endl;
							}
						}
					}
					else
					{
							if (s==t)
							{
								cout<<1<<endl;
							}
							else
							{
								if (s==jh||t==jh)
								{
									cout<<4<<endl;
								}
								else
								{
									cout<<9<<endl;
								}
							}
					}
				}
			}
		}
	}
	if (c>=5&&c<=8)
	{
		int n;
		cin>>n;
		for (int i=1;i<n;i++)
		{
			int u,v;
			cin>>u>>v;
			s[u].push_back(v);
			s[v].push_back(u);
		}
		int q;
		cin>>q;
		for (int i=1;i<=q;i++)
		{
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			for (int i=1;i<=n;i++)
			{
				vec[i].clear();
			}
			dfs(s,0);
			for (int i=1;i<=n;i++)
			{ 
				sort(vec[i].begin(),vec[i].end(),cmp2);
				vec[i].push_back(i); 
			}
			sort(vec+1,vec+n+1,cmp);
			int dpm=1;
			for (int i=1;i<=n;i++)
			{
				if (i!=1)
				{
					for (int j=0;j<min((int)vec[i-1].size()-1,(int)vec[i].size()-1);j++)
					{
						if (vec[i-1][j]!=vec[i][j])
						{
							if (vec[i-1][j]>vec[i][j])
							{
								dpm=i;
								break;
							}
						}
					}
					if (vec[i-1].size()!=vec[i].size())
					{
						dpm=i;
					}
					pm[vec[i][vec[i].size()-1]]=dpm;
				}
				else
				{
					pm[vec[i][vec[i].size()-1]]=1;
				}
			}
			if (pm[t]<=r)
			{
				cout<<1<<endl;
			}
			else
			{
				cout<<0<<endl;
			}
		}
	}
}
