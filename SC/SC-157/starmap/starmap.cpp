//0pts
#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
void init(int c,int t){return;}
int n,m,k,p,tot,cnt,mcnt;
bool g[N][N];
vector<int> res[N*N],ans[N*N];
void dfs2(int,int);
void dfs1(int step){
//	cout<<"step="<<step<<'\n';
//	for(int i=1;i<step;++i){
//		for(int v:res[i])	cout<<v<<' ';
//		cout<<'\n';
//	}
//	cout<<"cnt="<<cnt<<'\n';
	if(cnt>mcnt){
		mcnt=cnt;
		for(int i=1;i<step;++i)
			ans[i]=res[i];
		tot=step-1;
	}
	if(step>p)	return;
	dfs2(step,1);
}
void dfs2(int step,int cur){
	if((int)res[step].size()==k){
//		cout<<step<<':';
//		for(int v:res[step])	cout<<v<<' ';
		int d=0;
		for(int i=0;i<k;++i)
			for(int j=i+1;j<k;++j){
				int u=res[step][i],v=res[step][j];
				cnt+=g[u][v]?-1:1;
				d+=g[u][v]?-1:1;
				g[u][v]^=1;
			}
//		cout<<d<<'\n';
		if(d>=0)
			dfs1(step+1);
		for(int i=0;i<k;++i)
			for(int j=i+1;j<k;++j){
				int u=res[step][i],v=res[step][j];
				cnt+=g[u][v]?-1:1;
				g[u][v]^=1;
			}
		return;
	}
//	cout<<n<<'-'<<cur<<"+1:";
	if(n-cur+1>k-(int)res[step].size())	dfs2(step,cur+1);
//	else	cout<<0<<'\n';
	res[step].emplace_back(cur);
	dfs2(step,cur+1);
	res[step].pop_back();
}
void starmap(int _n,int _m,int _k,int _p,vector<int> u,vector<int> v){
	memset(g,0,sizeof g);
	n=_n;m=_m;k=_k;p=_p;
	for(int i=0;i<m;++i)
		g[u[i]][v[i]]=1;
	cnt=m;
	mcnt=-1;tot=0;
	dfs1(1);
	report(mcnt);
	for(int i=1;i<=tot;++i){
//		for(int v:ans[i])	cout<<v<<' ';
//		cout<<'\n';
		invert(ans[i]);
	}
}