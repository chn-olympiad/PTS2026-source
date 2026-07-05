#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define psb push_back
const int N=5e2+10;
void init(int c, int t){
	
}
int mx,a[N][N],d[N][N],pr[N],cnt[N];
vector<vector<int>>ans;
void chk(int n,int k,int p){
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j) a[i][j]=d[i][j];
	vector<vector<int>>sum;
	for(int i=1;i<n-k+2&&p;++i){
		vector<int>v;
		for(int j=i+1;j<=n&&p;++j) if(!a[pr[i]][pr[j]]){
			v.psb(pr[j]);
			if(v.size()==k-1){
				v.psb(pr[i]);
				for(int j:v)
					for(int k:v) a[j][k]^=(j!=k);
				sum.psb(v),--p,v.clear();
			}
		}
	}
	int cnt=0;
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j) cnt+=a[i][j];
	if(cnt/2>mx) mx=cnt/2,ans=sum;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	srand(time(0));
	for(int i=1;i<=n;++i)
		for(int j=1;j<=n;++j) d[i][j]=0;
	for(int i=0;i<m;++i) d[u[i]][v[i]]=d[v[i]][u[i]]=1;
	for(int i=1;i<=n;++i) pr[i]=i;
	mx=m,ans={};
	for(int i=1;i<=10000000/n/n;++i){
		random_shuffle(pr+1,pr+n+1);
		chk(n,k,p);
	}
	int mx2=0;
	if(k&1){
		for(int i=1;i<=n;++i) cnt[i]=0;
		for(int i=1;i<=n;++i)
			for(int j=1;j<=n;++j) cnt[i]+=d[i][j];
		for(int i=1;i<=n;++i) mx2+=cnt[i]&1;
	}
	mx2=n*(n-1)/2-mx2/2;
	if(mx2-mx>20) mx=mx2;
	report(mx);
	for(auto i:ans) invert(i);
}
