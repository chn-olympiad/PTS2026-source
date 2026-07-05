#define x first
#define y second
#include <bits/stdc++.h>
#include "starmap.h"
typedef std::pair<int,int> PII;
const int N=510,W=10,Lim=1e6;
int w[N][N];
int d[N];
PII nw[N];
int bt;
int np[N];
int nowt;
std::vector<int> nv;
std::vector<std::vector<int>> rpres;
void init(int c, int t) {
	return;
}
inline bool check(int k){
	int res=0;
	for(int i=1;i<=k;++i)
		for(int j=i+1;j<=k;++j){
			int a=np[i],b=np[j];
			if(w[a][b])
				--res;
			else
				++res;
		}
	return res>0;
}
bool find(int n,int k,int p,int cnt){
	++nowt;
	if(cnt==k+1)
		return check(k);
	sort(nw+p,nw+1+n);
	/*puts("*");
	for(int i=p;i<=n;++i)
		printf("%d %d\n",nw[i].x,nw[i].y);
	puts("*");*/
	for(int i=p;i<=n-k+cnt;++i){
		if(nowt>Lim)
			return 0;
		int a=nw[i].y;
		for(int j=i+1;j<=n;++j){
			int b=nw[j].y;
			if(w[a][b])
				nw[j].x+=W;
		}
		np[cnt]=a;
		if(find(n,k,i+1,cnt+1))
			return 1;
		for(int j=i+1;j<=n;++j){
			int b=nw[j].y;
			if(w[a][b])
				nw[j].x-=W;
		}
	}
	return 0;
}
inline bool get(int n,int k){
	for(int i=1;i<=n;++i)
		nw[i]={d[i],i};
	if(find(n,k,1,1))
		return 1;
	return 0;
}
inline void change(int k){
	for(int i=1;i<=k;++i)
		for(int j=i+1;j<=k;++j){
			int a=np[i],b=np[j];
			if(w[a][b]){
				w[a][b]=w[b][a]=0;
				--d[a],--d[b];
			}
			else{
				w[a][b]=w[b][a]=1;
				++d[a],++d[b];
			}
		}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	using namespace std;
	nowt=0;
	rpres.clear();
	memset(w,0,sizeof w);
	for(int i=0;i<u.size();++i){
		int a=u[i],b=v[i];
		w[a][b]=w[b][a]=1;
		++d[a],++d[b];
	}
	while(get(n,k)){
		change(k);
		nv.clear();
		for(int i=1;i<=k;++i)
			nv.push_back(np[i]);
		rpres.push_back(nv);
	}
	int res=0;
	for(int i=1;i<=n;++i)
		for(int j=i+1;j<=n;++j)
			if(w[i][j])
				++res;
	report(res);
	for(auto u:rpres){
		/*puts("----------");
		for(auto x:u)
			printf("%d ",x);
		puts("");*/
		invert(u);
	}
}