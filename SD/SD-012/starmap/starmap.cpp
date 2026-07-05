#include "starmap.h"
void init(int c, int t) {
    return;
}
int f[110][110],ans,now,a[110],ff[110][110];
vector<ll>vt[1010];
void dfs(ll x,ll cnt,ll tot){
	if(cnt>k)return;
	if(x==n+1){
		if(cnt!=k)return;
		for(ll i=1;i<=k;i++){
			for(ll j=i+1;j<=k;j++){
				if(ff[a[i]][a[j]])ff[a[i]][a[j]]=0,now--;
				else ff[a[i]][a[j]]=1,now++;
			}
		}
	}
	dfs(x+1,cnt);
	a[cnt+1]=x;
	dfs(x+1,cnt+1);
	a[cnt+1]=0; 
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    for(int i=0;i<m;i++){
    	f[u[i]][v[i]]=1;
    	f[v[i]][u[i]]=1;
	}
	ans=now=m;
	for(ll i=1;i<=p;i++){
		ll num=i;now=m;
		for(ll j=1;j<=num;j++){
			dfs(1,0,j);
		}
		for(ll j=1;j<=n;j++){
			for(ll l=1;l<=n;l++){
				ff[j][l]=f[j][l];
			}
		}
	}
	report(ans);
	
//    report(6);
//    invert(std::vector<int>{1, 3});
//    invert(std::vector<int>{1, 4});
//    invert(std::vector<int>{2, 4});
//    invert(std::vector<int>{3, 4});
}
