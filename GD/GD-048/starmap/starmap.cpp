#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
int C;
int n,m,k,p;
bool a[505][505];
vector<vector<int> >out;
void init(int c,int t){C=c;}
int sum=0;
void invert0(vector<int> t){
	out.emplace_back(t);
	for(auto i:t)for(auto j:t)
	if(i!=j)sum-=a[i][j],a[i][j]^=1,sum+=a[i][j];
}
namespace T1{
	bool b[505][505];
	int tmp[505];
	void work(){
		memcpy(b,a,sizeof(b));
		int len=100000/n/p;
		vector<vector<int> >out0[len+1];
		int mx=0,my=0,ma=-1;sum=m*2;
		for(int i=1;i<=n;++i)tmp[i]=i;
		mt19937 rng(time(0));
		for(int i=1;i<=len;++i){
			memcpy(a,b,sizeof(a));sum=m*2;
			for(int j=0;j<p;++j){
				shuffle(tmp+1,tmp+1+n,rng);
				vector<int> now;
				for(int x=1;x<=k;++x)now.emplace_back(tmp[x]);
				invert0(now);
				if(sum>ma)ma=sum,mx=i,my=j;
			}
			out0[i]=out;out.clear();
		}
		report(ma/2);
		memcpy(a,b,sizeof(a));
		for(int i=0;i<=my;++i)invert(out0[mx][i]);
	}
} 
int d[505],to[505];
void starmap(int _n,int _m,int _k,int _p,vector<int> u,vector<int> v){
	memset(a,0,sizeof(a));n=_n,m=_m,k=_k,p=_p;
	for(int i=0;i<m;++i)a[u[i]][v[i]]=a[v[i]][u[i]]=1;
	if(C<=4)T1::work();
	else if(C<=7){
		out.clear();
		for(int i=1,la;i<=n;++i){
			la=0;
			for(int j=1;j<=n;++j)
			if(!a[i][j]&&j!=i){
				if(!la)la=j;
				else invert0({i,j,la}),la=0;
			}
		}
		int cnt=0;
		for(int i=1;i<=n;++i)
		for(int j=i+1;j<=n;++j)
		cnt+=a[i][j];
		report(cnt);
		for(auto i:out)invert(i);
		return;
	}
	else return report(n*(n-1)/2),void();
}
/*

*/
