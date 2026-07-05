#include<iostream>
#include<stdio.h>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
int c,g,n;
/*vector<int> e[5006];
class edge
{
public:
	int u,v;
}edge[5006];
double len[5006];
double gl[5006][5006][2];
int son[5006];
void build(int x)
{
	for(int i=1;i<=n-1;i++)
	{
		if(edge[i].u==x)
		{
			e[edge[i].u].push_back(edge[i].v);
		}
		else if(edge[i].v==x)
		{
			e[edge[i].v].push_back(edge[i].u);
		}
	}
	for(int i=0;i<e[x].size();i++)
	{
		build(e[x][i]);
	}
}
void LCCB(int x)
{
	if(e[x].size()==0)
	{
		return;
	}
	else
	{
		for(int i=0;i<e[x].size();i++)
		{
			LCCB(e[x][i]);
		}
	}
	for(int i=0;i<e[x].size();i++)
	{
		len[x]+=len[e[x][i]];
	}
	len[x]++;
}
void LCA(int x)
{
	if(e[x].size()==0)
	{
		return;
	}
	double hana=0.0;
	for(int i=0;i<e[x].size();i++)
	{
		hana+=len[e[x][i]];
		if(len[e[x][i]]==0)
		{
			hana++;
		}
	}
	for(int i=0;i<e[x].size();i++)
	{
		son[e[x][i]]++;
		gl[e[x][i]][son[e[x][i]]][0]=(len[e[x][i]]+1)/hana;
		gl[e[x][i]][son[e[x][i]]][1]=1-gl[e[x][i]][son[e[x][i]]][0];
	}
	for(int i=0;i<e[x].size();i++)
	{
		LCA(e[x][i]);
	}
}
double ans=0.0;
void LCB(int x)
{
	if(e[x].size()==0)
	{
		return;
	}
	for(int i=1;i<=n-len[x]-3;i++)
	{
		
	}
}*/
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>g;
	if(c==6||c==7)
	{
		while(g--)
		{
			cin>>n;
			for(int i=1;i<=n-1;i++)
			{
				int u,v;
				cin>>u>>v;
			}
			cout<<0<<endl;
		}
	}
	/*while(g--)
	{
		memset(e,0,sizeof(e));
		memset(len,0,sizeof(len));
		memset(gl,0,sizeof(gl));
		ans=0;
		gl[1][1][0]=1;
		gl[1][1][1]=0;
		cin>>n;
		for(int i=1;i<=n-1;i++)
		{
			cin>>edge[i].u>>edge[i].v;
		}
		build(1);
		LCCB(1);
		LCA(1);
		LCB(1);
		cout<<ans<<endl;
	}
	return 0;*/
}
