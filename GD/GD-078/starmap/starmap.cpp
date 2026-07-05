#include<iostream>
#include<cstring>
#include<algorithm>
#include<vector>
#include"starmap.h"
using namespace std;
int read(){
	char c=getchar();int res=0,fg=1;
	while(c<'0'||c>'9'){if(c=='-')fg=-1;c=getchar();}
	while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+(c-'0'),c=getchar();
	return res*fg;
}
const int maxn=500+5;
int _C,n,m,k,p;
int G[maxn][maxn],deg[maxn],pt[maxn],pcnt;
vector<int>eu,ev;
int cur[maxn],au[maxn*maxn],av[maxn*maxn],acnt;
void dfs(int u){
	for(int i=cur[u];i<=n;i++){
		cur[u]=i+1;
		if(G[u][i]==1){
			G[u][i]=G[i][u]=0;
			dfs(i);
			au[++acnt]=u;av[acnt]=i;
//			cout<<au[acnt]<<' '<<av[acnt]<<' '<<au[acnt-1]<<' '<<av[acnt-1]<<endl;
		}
	}
}
void invert(int a,int b,int c){
	vector<int>qwq;
	qwq.push_back(a);
	qwq.push_back(b);
	qwq.push_back(c);
//	cout<<a<<' '<<b<<' '<<c<<endl;
	invert(qwq);
}
void solve1(){
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)if(i!=j)G[i][j]=1;
	for(int i=1;i<=n;i++)deg[i]=n-1;
	for(int i=0;i<m;i++){
		G[eu[i]][ev[i]]=G[ev[i]][eu[i]]=0;
		deg[eu[i]]--;deg[ev[i]]--;
	}
	pcnt=0,acnt=0;
	for(int i=1;i<=n;i++){
		if(deg[i]&1)pt[++pcnt]=i;
		cur[i]=1;
	}
	for(int i=1;i<=pcnt;i+=2){
		G[pt[i]][pt[i+1]]^=1;
		G[pt[i+1]][pt[i]]^=1;
	}
	report(n*(n-1)/2-pcnt/2);
	for(int i=1;i<=n;i++){
		deg[i]=0;
		for(int j=1;j<=n;j++)deg[i]+=G[i][j];
	}
	for(int i=1;i<=n;i++)dfs(i);
	for(int i=1,ta=0,tb=0;i<=acnt;i++){
		if(ta){
			if((au[i]==ta&&av[i]==tb)||av[i]==ta&&au[i]==tb)ta=0,tb=0;
			else{
				if(au[i]==tb){
					invert(tb,av[i],ta);tb=av[i];
				}
				if(av[i]==tb){
					 invert(tb,au[i],ta);tb=au[i];
				}
			}
		}else{
			if(au[i]==au[i+1])ta=av[i],tb=au[i];
			if(au[i]==av[i+1])ta=av[i],tb=au[i];
			if(av[i]==au[i+1])tb=av[i],ta=au[i];
			if(av[i]==au[i+1])tb=av[i],ta=au[i];	
		}
	}
}
void solve2(){
	cerr<<"wait"<<endl;
}
void starmap(int _n, int _m, int _k, int _p, std::vector<int> _u,std::vector<int> _v){
	n=_n,m=_m,k=_k,p=_p;
	eu=_u,ev=_v;
	if(k==3)solve1();
	else solve2();
}
void init(int c, int t){
	_C=c;
}

