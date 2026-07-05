#include "starmap.h"
int bz[507][507];
void init(int c, int t)
{
    return;
}
int lowbit(int x){return x&(-x);}
int cc(int x)
{
	int ans=0;
	while(x)
	{
		ans++;
		x-=lowbit(x);
	}
	return ans;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	if(k==3)
	{
		for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			bz[i][j]=0;
		for(int i=0;i<m;i++)
		{
			int x=u[i],y=v[i];
			bz[x][y]=bz[y][x]=1;
		}
		std::vector <int> d[507];
		for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
		{
			if(i==j||bz[i][j]==1) continue;
			d[i].push_back(j);
		}
		int s[500007][3],cnt=0;
		while(1)
		{
			int pan=0;
			for(int i=1;i<=n;i++)
			{
				int x=0,y=0;
				while(1)
				{
					int p=d[i].size();
					if(p==0) break;
					if(bz[i][d[i][p-1]]==1||d[i][p-1]==x) d[i].pop_back();
					else
					{
						if(x==0) x=d[i][p-1];
						else y=d[i][p-1];
						d[i].pop_back();
					}
					if(y>0) break;
				}
				if(y==0)
				{
					if(x>0) d[i].push_back(x);
					continue;
				}
				cnt++;
				s[cnt][0]=i,s[cnt][1]=x,s[cnt][2]=y;
				bz[i][x]=bz[x][i]=1;
				bz[i][y]=bz[y][i]=1;
				bz[x][y]^=1,bz[y][x]^=1;
				if(bz[x][y]==0) d[x].push_back(y),d[y].push_back(x);
				pan=1;
				break;
			}
			if(pan==0) break;
		}
		int ans=0;
		for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			ans+=bz[i][j];
		report(ans);
		for(int i=1;i<=cnt;i++)
		{
			std::vector <int> sc;
			sc.push_back(s[i][0]),sc.push_back(s[i][1]),sc.push_back(s[i][2]);
			invert(sc);
		}
		return;
	}
	if(n<=18)
	{
		for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			bz[i][j]=0;
		for(int i=0;i<m;i++)
		{
			int x=u[i],y=v[i];
			bz[x][y]=bz[y][x]=1;
		}
		int s[1007],cnt=0;
		while(1)
		{
			int pan=0;
			for(int i=0;i<(1<<n);i++)
			{
				if(cc(i)!=k) continue;
				int ans=0,t[27],t1=0;
				for(int j=1;j<=n;j++)
				{
					if(i&(1<<(j-1))) t[++t1]=j;
				}
				for(int x=1;x<=t1;x++)
				for(int y=x+1;y<=t1;y++)
				{
					if(bz[t[x]][t[y]]==1) ans--;
					else ans++;
				}
				if(ans>0)
				{
					for(int x=1;x<=t1;x++)
					for(int y=1;y<=t1;y++)
					{
						if(x!=y) bz[t[x]][t[y]]^=1;
					}
					s[++cnt]=i;
					pan=1;
					break;
				}
			}
			if(pan==0) break;
		}
		int ans=0;
		for(int i=1;i<=n;i++)
		for(int j=i+1;j<=n;j++)
			ans+=bz[i][j];
		report(ans);
		for(int i=1;i<=cnt;i++)
		{
			std::vector <int> sc;
			for(int j=1;j<=n;j++)
			{
				if(s[i]&(1<<(j-1))) sc.push_back(j);
			}
			invert(sc);
		}
		return;
	}
}
