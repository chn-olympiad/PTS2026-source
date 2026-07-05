#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int cnt=0,f[510][510];
int a[10000000][3],tot;
void init(int c, int t) {return;}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	memset(f,0,sizeof(f));
	cnt=0;
	tot=0;
	for(int i=0;i<m;i++) f[u[i]][v[i]]=f[v[i]][u[i]]=1,cnt++;
	//k==3
	int flot=1;
	while(flot)
	{
		flot=0;
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				for(int k=j+1;k<=n;k++)
				{
					if(f[i][j]+f[i][k]+f[j][k]<=1)
					{
						if(f[i][j]) cnt--;
						else cnt++;
						if(f[i][k]) cnt--;
						else cnt++;
						if(f[j][k]) cnt--;
						else cnt++;
						f[i][j]^=1;
						f[j][k]^=1;
						f[i][k]^=1;
						flot=1;
						a[++tot][0]=i;
						a[++tot][1]=j;
						a[++tot][2]=k;
					}
				}
			}
		}
	}
	report(cnt);
	if(tot<=p) for(int i=1;i<=tot;i++) invert(vector<int>{a[i][0],a[i][1],a[i][2]});
	return ;
}
//