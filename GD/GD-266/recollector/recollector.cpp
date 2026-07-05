#include <bits/stdc++.h>
using namespace std;
const int N=5010,mod=998244353;
int c,T,n,p[N][N],sp[2][N][N],L[N],sl[2][N],S[N],ans,inv[N],siz[N];
vector<int> ed[N];
inline void Add(int &x,int y){
	x=x+y>=mod?x+y-mod:x+y;
}
void dfs(int x,int fa){
	L[x]=1;
	int len=ed[x].size()-1;
	sl[1][len+1]=0;siz[x]=1;sp[0][0][0]=1;sp[1][len+1][0]=1;
	bool ok=0;
	for(int i=1;i<=len;i++){
		int v=ed[x][i];
		if(v==fa){
			sl[0][i]=sl[0][i-1];
			for(int j=0;j<=sl[0][i];j++) sp[0][i][j]=sp[0][i-1][j];
			continue;
		}
		ok=1;dfs(v,x);
		L[x]=max(L[v]+1,L[x]);
		for(int j=1;j<=sl[0][i-1]+L[v];j++) sp[0][i][j]=0;
		for(int j=sl[0][i-1];j>=0;j--){
			for(int k=1;k<=min(i,L[v]);k++) Add(sp[0][i][j+k],1ll*sp[0][i-1][j]*p[v][k]%mod);
		}
		sl[0][i]=sl[0][i-1]+L[v];
		siz[x]+=siz[v];
	}
	if(!ok){
		p[x][1]=1;
		return;
	}
	for(int i=len;i>=1;i--){
		int v=ed[x][i];
		if(v==fa){
			sl[1][i]=sl[1][i+1];
			for(int j=0;j<=sl[1][i];j++) sp[1][i][j]=sp[1][i+1][j];
			continue;
		}
		for(int j=1;j<=sl[1][i+1]+L[v];j++) sp[1][i][j]=0;
		for(int j=sl[1][i+1];j>=1;j--){
			for(int k=1;k<=min(i,L[v]);k++) Add(sp[1][i][j+k],1ll*sp[1][i+1][j]*p[v][k]%mod);
		}
		sl[1][i]=sl[1][i+1]+L[v];
	}
	for(int i=1;i<=len;i++){
		int v=ed[x][i];if(v==fa) continue;
		for(int j=0;j<=sl[0][len];j++) S[j]=0;
		for(int j=sl[0][i-1];j>=0;j--) for(int k=sl[1][i+1];k>=0;k--) Add(S[j+k],1ll*sp[0][i-1][j]*sp[1][i+1][k]%mod);
		int ret=0;
		for(int l=1;l<L[x];l++){
			for(int k=l;k<=sl[0][len];k++){
				Add(p[x][l+1],1ll*l*inv[k]%mod*S[k-l]%mod*p[v][l]%mod);
				Add(ret,1ll*l*inv[k]%mod*S[k-l]%mod*p[v][l]%mod);
			}
		}
		Add(ans,1ll*ret*(siz[x]-siz[v]-1)%mod);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	inv[1]=1;
	for(int i=2;i<=N-10;i++) inv[i]=mod-1ll*inv[mod%i]*(mod/i)%mod;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++) ed[i].clear(),ed[i].emplace_back(0);
		for(int i=1;i<n;i++){
			int x,y;cin>>x>>y;
			ed[x].emplace_back(y);ed[y].emplace_back(x);
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
/*
因为树固定 
p[u][l] 表示 u 的重链长度为 l 的概率
sum[u][l] 表示 u 的儿子的 l[v] 之和为 l 的概率


*/
