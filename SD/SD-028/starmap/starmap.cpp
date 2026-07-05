#include "starmap.h"

void init(int c, int t) {
    return;
}
bool g[505][505],vis[505];
int a[505];
std::vector<std::vector<int> >ans;
bool dfs(int dep,int k,int n){
	if(dep==k+1){
		int cntt=0,tot=0;
		for(int i=1;i<=k;i++){
			for(int j=i+1;j<=k;j++){
				tot++;
				cntt+=g[a[i]][a[j]];
			}
		}
		if(tot-cntt>cntt){
			std::vector<int> tmp;
			for(int i=1;i<=k;i++) tmp.push_back(a[i]);
			ans.push_back(tmp);
			for(int i=1;i<=k;i++)
				for(int j=i+1;j<=k;j++)
					g[a[i]][a[j]]=1-g[a[i]][a[j]],g[a[j]][a[i]]=1-g[a[j]][a[i]];
			for(int i=0;i<=n;i++) vis[i]=0;
			for(int i=1;i<=k;i++) a[i]=0;
			a[0]=1;
			return 1;
		}
		return 0;
	}
	for(int i=a[dep-1];i<=n;i++){
		if(!vis[i]){
			vis[i]=1;
			a[dep]=i;
			if(dfs(dep+1,k,n)) return 1;
			vis[i]=0;
		}
	}
	return 0;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	memset(g,0,sizeof g);
	ans.clear();
	for(int i=1;i<=k;i++) a[i]=0;
	a[0]=1;
	for(int i=0;i<m;i++) g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	int cnt=0;
	while(dfs(1,k,n)&&++cnt<p) ;
	int ans1=0;
	for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) ans1+=g[i][j];
	report(ans1);
	for(auto x:ans) invert(x);
}
