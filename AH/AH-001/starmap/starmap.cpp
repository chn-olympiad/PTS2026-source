#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);++i)
#define rp(i,a,b) for(int i=(a);i>=(b);--i)
int n,e[505][505],a[505],K;

int p[505],pt[505],mx;
vector<int>ans[250005];

void init(int c, int t) {
	return;
}
inline void ck() {
	int l=0;
	fr(i,1,K) fr(j,i+1,K) if(!e[p[i]][p[j]]) ++l;
	int z=2*l-(K-1)*K/2;
	if(z>mx) {
		mx=z;
		fr(i,1,K) pt[i]=p[i];
	}
	return ;
}
inline void dfs(int x,int y) {
	if(x>n&&y==K) return ck(),void();
	if(y+(n-x+1)<K) return ;
	if(y>K) return ;
	dfs(x+1,y);
	p[y+1]=x;
	dfs(x+1,y+1);
	return ;
}
random_device RD;
mt19937 mt(RD());
int h[505];
void starmap(int N, int m, int k, int P, std::vector<int> u, std::vector<int> v) {
	n=N;fr(i,1,n) fr(j,1,n) e[i][j]=0;K=k;
	fr(i,0,m-1) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	int cnt=0;
	fr(i,1,P) {
		mx=0;
		dfs(1,0);
		if(!mx&&i>=490) break;
		if(!mx) {
			fr(j,1,n) h[j]=j;
			shuffle(h+1,h+1+n,mt);
			++cnt;ans[cnt].clear();
			fr(j,1,K) pt[j]=h[j];
			fr(j,1,K) ans[cnt].push_back(h[j]);
			fr(j,1,K) fr(l,1,K) e[pt[j]][pt[l]]^=1;
		}
		else {
			fr(j,1,K) fr(l,1,K) e[pt[j]][pt[l]]^=1;
			ans[i].clear();++cnt;
			fr(j,1,K) ans[i].push_back(pt[j]);
		}
	}
	int an=0;
	fr(i,1,n) fr(j,i+1,n) if(e[i][j]) ++an;
	report(an);
	fr(i,1,cnt) invert(ans[i]);
	return ;
}
