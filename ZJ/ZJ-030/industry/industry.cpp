#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int c,n,m,dx[N],dx2[N],dep[N];
int nx[N][30];
int cnt,nm[N],cpy[N];
vector<int> e[N],id[N],q[N];
bool vis[N];
int c1(int x,int y,int r)
{
	if(dx[x]!=1)
	{
		return (int)((y==x? 1:2)<=r);
	}
	if(y==x)
	{
		return (int)(1<=r);
	}
	if(dx[y]==1)
	{
		return (int)(3<=r);
	}
	return (int)(2<=r);
}
void dfs(int x,int fa)
{
	nx[x][0]=fa;
	for(int i=1;i<=20;i++)
	{
		nx[x][i]=nx[nx[x][i-1]][i-1];
	}
	for(auto y:e[x])
	{
		if(y==fa)
		{
			continue;
		}
		dep[y]=dep[x]+1;
		dfs(y,x);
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
		if(dep[nx[x][i]]>=dep[y])
		{
			x=nx[x][i];
		}
	}
	if(x==y)
	{
		return x;
	}
	for(int i=20;i>=0;i--)
	{
		if(nx[x][i]!=nx[y][i])
		{
			x=nx[x][i];
			y=nx[y][i];
		}
	}
	return nx[x][0];
}
int cmp(vector<int> x,vector<int> y)
{
	if(x.size()==0&&y.size()==0)
	{
		return 0;
	}
	if(x.size()==0)
	{
		return -1;
	}
	if(y.size()==0)
	{
		return 1;
	}
	for(int i=x.size()-1,j=y.size()-1;i>=0&&j>=0;i--,j--)
	{
		if(x[i]<y[j])
		{
			return -1;
		}else if(x[i]>y[j])
		{
			return 1;
		}
	}
	if(x.size()<y.size())
	{
		return -1;
	}else if(x.size()>y.size())
	{
		return 1;
	}else
	{
		return 0;
	}
}
bool ducmp(int x,int y)
{
	return cmp(id[x],id[y])<0;
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int x,y,z,r,w,o1,o2;
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		cin>>x>>y;
		dx[x]++;dx[y]++;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	cin>>m;
	if(c==1)
	{
		int rt;
		for(int i=1;i<=n;i++)
		{
			if(dx[i]>1)
			{
				rt=i;
				break;
			}
		}
		for(int i=1;i<=m;i++)
		{
			cin>>x>>y>>o1>>o2>>r;
			if(o1==0&&o2==0)
			{
				w=c1(x,y,r);
			}else if(o1==0&&o2==1)
			{
				if(x==y)
				{
					w=c1(x,y,r);
				}else if(dx[x]==1&&dx[y]==1)
				{
					w=c1(x,y,r)+c1(x,rt,r)+c1(x,x,r);
				}else
				{
					w=c1(x,y,r)+c1(x,x,r);
				}
			}else if(o1==1&&o2==0)
			{
				if(x==y)
				{
					w=c1(x,y,r);
				}else if(dx[x]==1&&dx[y]==1)
				{
					w=c1(x,y,r)+c1(rt,y,r)+c1(y,y,r);
				}else
				{
					w=c1(x,y,r)+c1(y,y,r);
				}
			}else
			{
				if(x==y)
				{
					w=c1(x,y,r);
				}else if(dx[x]==1&&dx[y]==1)
				{
					w=c1(x,x,r)+c1(rt,x,r)+c1(y,x,r)+c1(x,rt,r)+c1(rt,rt,r)+c1(y,rt,r)+c1(x,y,r)+c1(rt,y,r)+c1(y,y,r);
				}else
				{
					w=c1(x,x,r)+c1(x,y,r)+c1(y,x,r)+c1(y,y,r);
				}
			}
			cout<<w<<"\n";
		}
		return 0;
	}
	if(c==2)
	{
		dep[1]=1;
		dfs(1,0);
		while(m--)
		{
			cin>>x>>y>>o1>>o2>>r;
			if(o1==1&&o2==1)
			{
				z=lca(x,y);
				cout<<dep[x]+dep[y]-dep[z]*2+1<<"\n";
			}else if(o1==0&&o2==0)
			{
				cout<<(x==y? 1:0)<<"\n";
			}else
			{
				cout<<1<<"\n";
			}
		}
		return 0;
	}
	while(m--)
	{
		cin>>x>>y>>o1>>o2>>r;
		if(x==y)
		{
			cout<<1<<"\n";
			continue;
		}
		if(r==1)
		{
			cout<<(x==y? 1:0)<<"\n";
			continue;
		}
		if(r==2)
		{
			bool fflg=0;
			for(auto i:e[x])
			{
				if(i==y)
				{
					fflg=1;
					break;
				}
			}
			if(!fflg)
			{
				cout<<0<<"\n";
				continue;
			}
		}
		cnt=0;
		for(int i=1;i<=n;i++)
		{
			nm[i]=cpy[i]=0;
			id[i].clear();
			q[i].clear();
			vis[i]=0;
			dx2[i]=dx[i];
		}
		for(int i=1;i<=n;i++)
		{
			if(i!=x&&dx[i]==1)
			{
				q[1].push_back(i);
				vis[i]=1;
			}
		}
		bool bflg=0;
		int sl=1,sr=1;
		while(cnt<n-1&&sl<=sr)
		{
			if(sl>1)
			{
				sort(q[sl].begin(),q[sl].end(),ducmp);
			}
			for(int lb=0,rb;lb<q[sl].size();lb=rb+1)
			{
				rb=lb;
				while(rb+1<q[sl].size()&&cmp(id[q[sl][lb]],id[q[sl][rb+1]])==0)
				{
					rb++;
				}
				cnt++;
				cpy[cnt]=rb-lb+1;
				sr++;
				bool flg=0;
				for(int j=lb;j<=rb;j++)
				{
					nm[q[sl][j]]=cnt;
					if(q[sl][j]==y)
					{
						bflg=1;
						break;
					}
					for(auto k:e[q[sl][j]])
					{
						if(!vis[k]&&k!=x)
						{
							dx2[k]--;
							id[k].push_back(cnt);
							if(dx2[k]==1)
							{
								vis[k]=1;
								// cout<<"in"<<k<<"\n";
								q[sr].push_back(k);
								flg=1;
							}
						}
					}
				}
				if(bflg)
				{
					break;
				}
				cnt+=rb-lb;
				if(!flg)
				{
					sr--;
				}
			}
			if(bflg)
			{
				break;
			}
			sl++;
			// cout<<sl<<" "<<sr<<"\n";
		}
		cout<<(n-nm[y]+2-cpy[nm[y]]<=r? 1:0)<<"\n";
	}
}