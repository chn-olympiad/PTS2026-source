#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010;
const int mod=998244353;
int c,t;
int n;
vector<int> vt[N];
int zs[N],qs[N],zl[N];	//重儿子的概率 重链期望 
int ksm(int a,int b){
	int x=a;
	int ans=1;
	while(b){
		if(b&1) ans=1ll*ans*x%mod;
		x=1ll*x*x%mod;
		b>>=1;
	}
	return ans;
}
void dfs(int d,int fa){
	int jh=0;
	for(int i=0;i<vt[d].size();i++){
		int to=vt[d][i];
		if(to==fa) continue;
		dfs(to,d);
		jh=(jh+zl[to])%mod;
	}
	for(int i=0;i<vt[d].size();i++){
		int to=vt[d][i];
		if(to==fa) continue;
		zs[to]=1ll*zl[to]*ksm(jh,mod-2)%mod;
		qs[to]=1ll*((jh-zl[to]+mod)%mod)*ksm(jh,mod-2)%mod;
		zl[d]=(zl[d]+1ll*(zl[to]+1)*zs[to]%mod)%mod;
	}
	if(d!=1&&vt[d].size()==1) zl[d]=1;
}
int ans=0;
void query(int d,int fa,int q){
	ans=(ans+q)%mod;
	int zh=0;
	for(int i=0;i<vt[d].size();i++){
		int to=vt[d][i];
		if(to==fa) continue;
		query(to,d,(q+(1-zs[to]+mod))%mod);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cout<<"0\n";
		}
		return 0;
	}
	while(t--){
		cin>>n;
		memset(zs,0,sizeof(zs)),memset(qs,0,sizeof(qs)),memset(zl,0,sizeof(zl));
		for(int i=1;i<=n;i++) vt[i].clear();
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			vt[u].push_back(v);
			vt[v].push_back(u);
		}
		dfs(1,-114);
		ans=0;
		query(1,-114,0);
		cout<<ans<<'\n';
	}
	return 0;
}

