#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define llg long long 

const int N=505*505;
bool nbr[505][505];
int deg[505],stk[N],top,hig[505],n;
bool instk[505];

bool XZ=false;

inline void Draw(vector<int>vec)
{
	// cerr<<"wenhao\n";
	vector<int>tmp;
	for(int i=2;i<vec.size();i++)
	{
		tmp.clear();
		tmp.push_back(vec[0]);
		tmp.push_back(vec[i-1]);
		tmp.push_back(vec[i]);
		// cerr<<vec[0]<<" "<<vec[i-1]<<" "<<vec[i]<<"\n";
		invert(tmp);
	}
	return ;
}

void euler(int x)
{
	// cerr<<x<<"\n";
	for(int y=hig[x];y<=n;y=hig[x])
	{
		hig[x]=y+1;
		if(nbr[x][y])
			nbr[x][y]=nbr[y][x]=0,euler(y);
	}
	stk[++top]=x;
	if(instk[x]==true)
	{
		vector<int>tmp;
		for(int i=top;stk[i]!=x||i==top;i--)
			tmp.push_back(stk[i]),instk[stk[i]]=false;
		top-=tmp.size();
		Draw(tmp);
	}
	instk[x]=true;
	return ;
}

void starmap(int nnn,int m,int k,int p,vector<int>u,vector<int>v)
{
	n=nnn;
	for(int i=1;i<=n;i++)
	{
		deg[i]=n-1,instk[i]=false,hig[i]=1;
		for(int j=1;j<=n;j++)
			nbr[i][j]=1;
		nbr[i][i]=0;
	}
	for(int i=0;i<m;i++)
	{
		nbr[u[i]][v[i]]=nbr[v[i]][u[i]]=0;
		deg[u[i]]--;
		deg[v[i]]--;
	}
	vector<int>tmp;
	for(int i=1;i<=n;i++)
		if(deg[i]&1)
			tmp.push_back(i);
	int ans=n*(n-1)/2-((int)(tmp.size())>>1);
	// cerr<<ans<<"\n";
	report(ans);
	if(XZ==false)
		return ;
	// cerr<<"?\n";
	for(int i=0;i<tmp.size();i+=2)
	{
		int x=tmp[i],y=tmp[i+1];
		nbr[x][y]^=1;
		nbr[y][x]^=1;
		// cerr<<"I "<<x<<" "<<y<<"\n";
	}
	euler(1);
	return ;
}

void init(int c,int t)
{
	if(c>=5&&c<=7)
		XZ=true;
	return ;
}