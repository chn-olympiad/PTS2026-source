#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
bool flag;
bool flagg;
void init (int c, int t)
{
	flag=(c==5||c==6||c==7);
	flagg=(c==1||c==2);
    return;
}
bool f[1020][1020];
vector <vector <int>> final_ans;
void starmap (int n,int m,int k,int p,vector <int> u,vector <int> v)
{
	int i,j,o;
	for (i=1;i<=n;i++)
	{
		for (j=1;j<=n;j++)
		{
			f[i][j]=false;
		}
	}
    for (i=0;i<m;i++)
    {
    	f[u[i]][v[i]]=true;
    	f[v[i]][u[i]]=true;
	}
	final_ans.clear();
	long long ans=m;
	long long t=0;
	if (flag)
	{
		for (i=1;t<p&&i<=n;i++)
		{
			for (j=i+1;t<p&&j<=n;j++)
			{
				for (o=j+1;t<p&&o<=n;o++)
				{
					long long cnt=f[i][j]+f[i][o]+f[j][o];
					if (cnt==0)
					{
						ans+=3;
						vector <int> w;
						w.push_back(i);
						w.push_back(j);
						w.push_back(o);
						f[i][j]^=true;f[i][o]^=true;f[j][o]^=true;
						final_ans.push_back(w);w.clear();
						t++;
					}
				}
			}
		}
		int kkk;
		for (kkk=1;kkk<=13;kkk++)
		{
			for (i=1;t<p&&i<=n;i++)
			{
				for (j=i+1;t<p&&j<=n;j++)
				{
					for (o=j+1;t<p&&o<=n;o++)
					{
						long long cnt=f[i][j]+f[i][o]+f[j][o];
						if (cnt==1)
						{
							ans+=1;
							vector <int> w;
							w.push_back(i);
							w.push_back(j);
							w.push_back(o);
							f[i][j]^=true;f[i][o]^=true;f[j][o]^=true;
							final_ans.push_back(w);w.clear();
							t++;
						}
					}
				}
			}
		}
			
	}
	report(ans);
	for (i=0;i<t;i++)
	{
		invert(final_ans[i]);
	}
	return;
}
