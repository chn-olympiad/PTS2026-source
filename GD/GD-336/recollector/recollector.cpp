#include "bits/stdc++.h"
using namespace std;
#define int long long
static const int mod=998244353;
int n;
int l[5005],w[5005],f[5005],s[5005],answer[5005];
vector<int> g[5005],son[5005];
int qpow(int a,int b){
	if(!b) return 1;
	int ans=qpow(a,b>>1);
	return ans*ans%mod*(b&1?a:1)%mod;
}
void dfs(int x,int lst){
	f[x]=lst;
	for(int i:g[x])
		if(i!=lst) dfs(i,x);
}
void dg2(int x){
	for(int i:son[x]) dg2(i);
	l[x]=1;
	for(int i:son[x])
		if(w[i]) return void(l[x]+=l[i]);
}
void dg3(int x){
	s[x]=s[f[x]]+!w[x];
	if(x==1) s[x]=0;
	for(int i:son[x]) dg3(i);
}
void dg(int x){
	if(x>n){
		for(int i=1;i<=n;i++){
			int cnt=0;
			for(int j:son[i]) cnt+=w[j];
			if(!son[i].empty() && cnt!=1) return; 
		}
		dg2(1);
		dg3(1);
		int p=1;
		for(int i=1;i<=n;i++)
			if(w[i]){
				int cnt=0;
				for(int j:son[f[i]]) cnt+=l[j];
				p=p*l[i]%mod*qpow(cnt,mod-2)%mod;
			} 
		for(int i=1;i<=n;i++) answer[i]=(answer[i]+s[i]*p%mod)%mod;
		return;
	}
	w[x]=0;
	dg(x+1);
	w[x]=1;
	dg(x+1);
}
signed main(void){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);	
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++) g[i].clear(),son[i].clear(),answer[i]=0;
		for(int i=1,u,v;i<n;i++)
			cin>>u>>v,g[u].push_back(v),g[v].push_back(u);
		if(n>20){cout<<0<<'\n';continue;}
		dfs(1,0);
		for(int i=1;i<=n;i++) son[f[i]].push_back(i);
		dg(2);
		int ans=0;
		for(int i=1;i<=n;i++) ans=(ans+answer[i])%mod;
		cout<<ans<<'\n';
	}
	fclose(stdin);
	fclose(stdout);
}
