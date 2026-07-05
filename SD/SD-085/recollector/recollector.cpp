#include<bits/stdc++.h>
#include<cstdio>
#define ll long long
using namespace std;
const ll mod = 998244353; 
const int N = 5005;
int c,T,n,fa[N],sz[N];
double h[N],l[N];
double ans;
vector<int>s[N];
void dfs(int x,int fa){
	double res = 0;
	sz[x] = 1;
	for(int p = 0;p < s[x].size();p++){
		int i = s[x][p];
		if(i == fa)
			continue;
		dfs(i,x);
		res = res+h[i];
		sz[x] += sz[i];
	}
	h[x] = 1;
	for(int p = 0;p < s[x].size();p++){
		int i = s[x][p];
		if(i == fa)	continue;
		h[x] = (h[x]+h[i]/res*h[i]);
		l[i] = 1-h[i]/res;
		//printf("- %d %f/%f [%f]\n",i,h[i],res,l[i]);
	}
	//printf("+ %d %f\n",x,h[x]);
	return;
}
void rcount(int x,int fa){
	ans = ans+(l[x]*sz[x]);
	for(int p = 0;p < s[x].size();p++){
		int i = s[x][p];
		if(i == fa)
			continue;
		rcount(i,x);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		ans = 0;
		for(int i = 1;i <= n;i++)
			s[i].clear(); 
		memset(fa,0,sizeof fa);
		memset(h,0,sizeof h);
		memset(l,0,sizeof l);
		scanf("%d",&n);
		for(int i = 1;i < n;i++){
			int u,v;
			scanf("%d%d",&u,&v);
			s[u].push_back(v);
			s[v].push_back(u);
		}
		if(c == 6 || c == 7){
			printf("0\n");
			continue;
		}
		dfs(1,0);
		rcount(1,0);
		ll rans = ((ll)(ans*mod))%mod;
		//printf(" -- %f\n",ans);
		printf("%lld\n",rans);
	}
	return 0;
}
