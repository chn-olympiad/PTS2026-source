#include<set>
#include<map>
#include<ctime>
#include<cmath>
#include<queue>
#include<stack>
#include<cstdio>
#include<vector>
#include<string>
#include<bitset>
#include<cstring>
#include<cstdlib>
#include<numeric>
#include<iostream>
#include<algorithm>
#include"starmap.h"
using namespace std;
const int MAXN=512;
const int N=500;
const int INF=0x3f3f3f3f;
const long long LINF=0x3f3f3f3f3f3f3f3f;
int sid;
void init(int c,int t){
	sid=c;
}
int n,m,k;
bitset <MAXN> G[MAXN];
int deg[MAXN];
vector <vector<int>> ans;
inline void chk(int a,int b,int c,int d){
	G[a][b]=!G[a][b];
	G[a][d]=!G[a][d];
	G[c][b]=!G[c][b];
	G[c][d]=!G[c][d];
	G[b][a]=!G[b][a];
	G[b][c]=!G[b][c];
	G[d][a]=!G[d][a];
	G[d][c]=!G[d][c];
	vector <int> s,t;
	for(int i=1;i<=n&&(int)s.size()<k-2;i++)
	{
		if(i^a&&i^b&&i^c&&i^d){
			s.push_back(i);
		}
	}
	s.push_back(a);
	s.push_back(b);
	ans.push_back(s);
	s.pop_back();
	s.push_back(d);
	ans.push_back(s);
	s.pop_back();
	s.pop_back();
	s.push_back(c);
	s.push_back(b);
	ans.push_back(s);
	s.pop_back();
	s.push_back(d);
	ans.push_back(s);
}
inline bool sol(){
	bitset <MAXN> t;
	for(int i=1;i<=n;i++)
	{
		deg[i]=G[i].count();
		if(deg[i]>1){
			t[i]=true;
		}
	}
	for(int i=1;i<=n;i++)
	{
		if(deg[i]>1&&(G[i]&t).any()){
			bitset <MAXN> cur=G[i]&t;
			for(int j=cur._Find_first();j<=n;j=cur._Find_next(j))
			{
				int x=0,y=0;
				if((G[i]&G[j]).count()==deg[i]-1){
					continue;
				}
				for(int k=1;k<=n;k++)
				{
					if(G[i][k]&&k^j&&!G[j][k]){
						x=k;
						break;
					}
				}
				if(!x){
					continue;
				}
				for(int k=1;k<=n;k++)
				{
					if(G[j][k]&&k^i&&k^x){
						y=k;
						break;
					}
				}
				chk(x,i,j,y);
				return true;
			}
		}
	}
	for(int i=1;i<=n;i++)
	{
		if(deg[i]>=4){
			int a=G[i]._Find_first();
			int b=G[i]._Find_next(a);
			int c=G[i]._Find_next(b);
			int d=G[i]._Find_next(c);
			chk(a,i,d,c);
			chk(c,i,b,a);
			return true;
		}
	}
	if(t.count()>1){
		int i=t._Find_first();
		int j=t._Find_next(i);
		int a=G[i]._Find_first();
		int b=G[i]._Find_next(a);
		int c=G[j]._Find_first();
		int d=G[j]._Find_next(c);
		if(!(a==c||a==d||b==c||b==d)){
			chk(i,a,c,j);
			chk(i,b,d,j);
			return true;
		}
		return false;
	}
	int i=t._Find_first();
	if(deg[i]==2){
		int a=G[i]._Find_first();
		int b=G[i]._Find_next(a);
		if(G[a][b]){
			return false;
		}
		for(int j=1;j<=n;j++)
		{
			if(!G[i][j]&&deg[j]){
				int c=G[j]._Find_first();
				chk(a,b,c,j);
				chk(j,a,i,b);
				return sol();
			}
		}
	}
	return false;
}
inline bool sol3(){
	for(int i=1;i<=n;i++)
	{
		if(G[i].count()>1){
			int j=G[i]._Find_first(),k=G[i]._Find_next(j);
			ans.push_back(vector<int>{i,j,k});
			G[i][j]=!G[i][j];
			G[i][k]=!G[i][k];
			G[j][i]=!G[j][i];
			G[j][k]=!G[j][k];
			G[k][i]=!G[k][i];
			G[k][j]=!G[k][j];
			return true;
		}
	}
	return false;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	::n=n;
	::m=m;
	::k=k;
	for(int i=1;i<=n;i++)
	{
		G[i].reset();
		for(int j=1;j<=n;j++)
		{
			G[i][j]=true;
		}
		G[i][i]=false;
	}
	for(int i=0;i<m;i++)
	{
		G[u[i]][v[i]]=false;
		G[v[i]][u[i]]=false;
	}
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				if(G[i][j]){
					invert(vector <int>{i,j});
				}
			}
		}
		return ;
	}
	ans.clear();
	if(k==3){
		while(sol3());
		int cnt=0;
		for(int i=1;i<=n;i++)
		{
			cnt+=G[i].count();
		}
		report(n*(n-1)/2-cnt/2);
		for(vector <int>&x:ans)
		{
			invert(x);
		}
		return ;
	}
	for(int i=1;i<=n;i++)
	{
		deg[i]=G[i].count();
	}
	while(sol());
	int L=k;
	if(~k&1){
		L=k&2?1:2;
		while(m+L<=n*(n-1)/2)
		{
			m+=L;
		}
		report(m);
		int cnt=0;
		for(int i=1;i<=n;i++)
		{
			cnt+=G[i].count();
		}
		if(n*(n-1)/2-cnt/2==m&&ans.size()<=p){
			for(vector <int>&x:ans)
			{
				invert(x);
			}
		}
	}
	else{
		int cnt=0;
		for(int i=1;i<=n;i++)
		{
			cnt+=G[i].count();
		}
		report(n*(n-1)/2-cnt/2);
		if(ans.size()>p){
			return ;
		}
		for(vector <int>&x:ans)
		{
			invert(x);
		}
	}
}