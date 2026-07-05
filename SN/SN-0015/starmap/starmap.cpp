//SN-0015 YangRuibin TYZ
#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;

//环境变量配置不生效，没办法指令编译，只能这样了。 
//#define LOCAL_TEST//提交时一定一定一定要记得注释掉！！！ 

#ifdef LOCAL_TEST
#include "grader.cpp"
#endif

const int N=505;
int type,T;
int vis[N][N];

void init(int c,int t)
{
	type=c,T=t;
}

void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v)
{
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)vis[i][j]=0;
	int ans=0;
	for(int i=0;i<m;i++)vis[u[i]][v[i]]=vis[v[i]][u[i]]=1,++ans;
	vector<vector<int> >op;
	for(int i=1;i<=n;i++)
		for(int j=1;j<i;j++)
			for(int kk=1;kk<j;kk++)
			{
				if(kk==i||kk==j)continue;
				if(vis[i][j]+vis[i][kk]+vis[j][kk]<=1)
				{
					ans+=3-2*(vis[i][j]+vis[i][kk]+vis[j][kk]);
					vis[i][j]^=1,vis[i][kk]^=1,vis[j][kk]^=1;
					vis[j][i]^=1,vis[kk][i]^=1,vis[kk][j]^=1;
					vector<int>nw={kk,j,i};
					if(k>3)
					{
						int now=3;
						for(int ii=1;ii<=n;ii++)
						{
							if(ii==i||ii==j||ii==k)continue;
							nw.push_back(ii),++now;
							if(now==k)break;
						}
					}
					op.push_back(nw);
					break;
				}
			}
	#ifdef LOCAL_TEST
//	cerr<<ans<<"%%%\n";
//	cerr<<op.size()<<"^^^\n";
	#endif
	report(ans);
	for(auto &pp:op)invert(pp);
}

