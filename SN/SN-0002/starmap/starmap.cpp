#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int K,NN,s[N],vis[N][N],a[N],b[N],tot;
vector<int>V[N*N];
void init(int c,int t)
{
	return;
}
void add()
{
	vector<int>s;
	for(int i=0;i<K;i++)s.push_back(a[i]);
	V[++tot]=s;
}
void calc1(int a,int b,int c,int d)
{
	vector<int>s;
	int cnt=0;
	for(int i=1;i<=NN;i++)
		if(i!=a&&i!=b&&i!=c&&i!=d)
		{
			s.push_back(i);
			if(s.size()==K-2)break;
		}
	s.push_back(a),s.push_back(b),V[++tot]=s,s.pop_back(),s.pop_back();
	s.push_back(b),s.push_back(c),V[++tot]=s,s.pop_back(),s.pop_back();
	s.push_back(c),s.push_back(d),V[++tot]=s,s.pop_back(),s.pop_back();
	s.push_back(d),s.push_back(a),V[++tot]=s,s.pop_back(),s.pop_back();
}
void calc0(int x,int y,int z)
{
	int cnt=1;
	a[0]=y;
	for(int i=1;i<=NN;i++)
		if(i!=x&&i!=y&&i!=z)
		{
			a[cnt++]=i;
			if(cnt==K-1)break;
		}
	a[cnt]=x,add(),a[cnt]=z,add();
	for(int i=1;i<cnt;i+=2)calc1(x,a[i],z,a[i+1]);
}
void flip(int x,int y)
{
	vis[x][y]^=1,vis[y][x]^=1;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	v.clear(),K=k,tot=0,NN=n;
	for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)vis[i][j]=1;
	for(int i=1;i<=n;i++)s[i]=(n-1)&1;
	for(int i=0;i<m;i++)s[u[i]]^=1,s[v[i]]^=1,vis[min(u[i],v[i])][max(u[i],v[i])]=0;
	if(k==2)
	{
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(vis[i][j])
				{
					vector<int>V;
					V.push_back(i),V.push_back(j),invert(V);
				}
	}
	else if(k==3)
	{
		int cnt=0;
		for(int i=1;i<=n;i++)cnt+=s[i];
		for(int i=1;i<n;i++)
		{
			vector<int>S;
			int lst=0;
			for(int j=i+1;j<=n;j++)
				if(vis[i][j])
				{
					if(lst)a[0]=i,a[1]=j,a[2]=lst,add(),vis[i][j]^=1,vis[i][lst]^=1,vis[lst][j]^=1,lst=0;
					else lst=j;
				}
			if(s[i])
			{
				if(s[lst])s[lst]=0;
				else
				{
					for(int j=i+1;j<=n;j++)
						if(s[j])
						{
							a[0]=i,a[1]=j,a[2]=lst,add(),vis[i][j]^=1,vis[i][lst]^=1;
							if(j<lst)vis[j][lst]^=1;
							else vis[lst][j]^=1;
							s[j]=0;
							break;
						}
				}
			}
		}
		report(n*(n-1)/2-cnt/2);
		for(int i=1;i<=tot;i++)invert(V[i]);
	}
	else if(!(k&1))
	{
		for(int i=1;i<n-1;i++)
		{
			int lst=0;
			if(s[i])
			{
				for(int j=i+1;j<=n;j++)
					if(s[j]==1)
					{
						int x=i+1;
						while(x==j)x++;
						calc0(i,x,j),s[i]=0,s[j]=0,flip(i,x),flip(x,j);
						break;
					}
			}
			for(int j=i+1;j<=n;j++)
				if(vis[i][j])
				{
					if(lst)
					{
						if(i+2==n)calc0(lst,i,j),flip(lst,i),flip(i,j);
						else
						{
							int x=i+1;
							while(x==lst||x==j)x++;
							calc1(i,j,x,lst),flip(i,j),flip(j,x),flip(x,lst),flip(lst,i);
						}
						lst=0;
					}
					else lst=j;
				}
		}
		report(n*(n-1)/2-vis[n-1][n]);
		for(int i=1;i<=tot;i++)
		{
			//for(auto x:V[i])printf("%d ",x);
			//putchar('\n');
			invert(V[i]);
		}
	}
	else
	{
		for(int i=1;i<=n-3;i++)
		{
			int lst=0,num=0;
			for(int j=i+1;j<=n;j++)
				if(vis[i][j])
				{
					if(lst)
					{
						int x=i+1;
						while(x==lst||x==j)x++;
						calc1(i,j,x,lst),flip(i,j),flip(j,x),flip(x,lst),flip(lst,i),lst=0;
					}
					else lst=j;
				}
			if(lst)
			{
				for(int j=i+1;j<=n;j++)
					if(j!=lst&&s[j])
					{
						int x=i+1;
						while(x==j||x==lst)x++;
						calc1(i,lst,x,j),flip(i,lst),flip(lst,x),flip(x,j),flip(j,i),s[i]=s[j]=0;
						break;
					}
			}
			for(int j=i+1;j<=n;j++)num+=vis[i][j];
		}
		int ans=n*(n-1)/2;
		for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)ans-=vis[i][j];
		report(ans);
		for(int i=1;i<=tot;i++)invert(V[i]);
	}
}

