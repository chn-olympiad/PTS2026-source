#include"starmap.h"
using namespace std;

struct node
{
	int tot;
	vector<vector<int> > las;
	int a[505][505];
}dp[10005][2],tem[10005][2];


void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	for(int i=0;i<u.size();i++)
		dp[0][0].a[u[i]][v[i]]=dp[0][0].a[v[i]][u[i]]=1;
	for(int j=1;j<=n;j++)
		for(int k=j+1;k<=n;k++)
			if(dp[0][0].a[j][k])
				dp[0][0].tot++;
	for(int i=0;i<(1<<n);i++)
	{
		int t=0;
		for(int j=0;j<n;j++)
			if((i>>j)&1)
				t++;
		if(t!=k)
			continue;
		vector<int> s;
		for(int j=0;j<n;j++)
			if((i>>j)&1)
				s.push_back(j+1);
		dp[i][1]=dp[0][0];
		for(int j=0;j<s.size();j++)
			for(int k=j+1;k<s.size();k++)
			{
				dp[i][1].a[s[j]][s[k]]^=1;
				dp[i][1].a[s[k]][s[j]]^=1;
			}
		for(int j=1;j<=n;j++)
			for(int k=j+1;k<=n;k++)
				if(dp[i][1].a[j][k])
					dp[i][1].tot++;
	}
	for(int t=2;t<=p;t++)
	{
		for(int st=0;st<(1<<n);st++)
		{
			int t=0;
			for(int j=0;j<n;j++)
				if((st>>j)&1)
					t++;
			if(t!=k)
				continue;
			for(int i=0;i<(1<<n);i++)
			{
				t=0;
				for(int j=0;j<n;j++)
					if((i>>j)&1)
						t++;
				if(t!=k)
					continue;
				vector<int> s;
				for(int j=0;j<n;j++)
					if((i>>j)&1)
						s.push_back(j+1);
				tem[i][t&1]=dp[st][(t&1)^1];
				for(int j=0;j<s.size();j++)
					for(int k=j+1;k<s.size();k++)
					{
						tem[i][t&1].a[s[j]][s[k]]^=1;
						tem[i][t&1].a[s[k]][s[j]]^=1;
					}
				for(int j=1;j<=n;j++)
					for(int k=j+1;k<=n;k++)
						if(tem[i][t&1].a[j][k])
							tem[i][t&1].tot++;
				if(tem[i][t&1].tot>dp[i][t&1].tot)
				{
					dp[i][t&1]=tem[i][t&1];
					dp[i][t&1].las.push_back(s);
				}
			}
		}
	}
	int mx=0;
	for(int i=0;i<(1<<n);i++)
	{
		int t=0;
		for(int j=0;j<n;j++)
			if((i>>j)&1)
				t++;
		if(t!=k)
			continue;
		if(dp[i][p&1].tot>dp[mx][p&1].tot)
			mx=i;
	}
	report(dp[mx][p&1].las.size());
	for(int i=0;i<dp[mx][p&1].las.size();i++)
		invert(dp[mx][p&1].las[i]);
}
