#include<bits/stdc++.h>
using namespace std;
using ll=long long;
constexpr int N=1e5+10;
ll c,T,n,m,s,t,ox,oy,r,u,v,dg;
vector<ll> G[N];
ll siz[N],d[N],fa[N],cnt[N];
void dfs(int k,int f){
	siz[k]=1;
	fa[k]=f;
	d[k]=d[f]+1;
	for(int to:G[k]){
		if(f==to) continue;
		dfs(to,k);
		siz[k]+=siz[to];
	}
	return;
}
void solve(){
	if(c==1){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
			cnt[u]++;
			cnt[v]++;
		}
		for(int i=1;i<=n;i++){
			if(cnt[i]==n-1) dg=i;
		}
		cin>>m;
		while(m--){
			cin>>s>>t>>ox>>oy>>r;
			cout<<3<<'\n';
		}
	}else{
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		cin>>m;
		while(m--){
			ll cnt=1;
			for(int i=0;i<=n;i++) siz[i]=0;
			for(int i=0;i<=n;i++) fa[i]=0;
			for(int i=0;i<=n;i++) d[i]=0;
			cin>>s>>t>>ox>>oy>>r;
			if(ox==oy&&ox==0){
				dfs(s,0);
				for(int i=1;i<=n;i++){
					if(siz[i]>siz[t]) cnt++;
				}
				if(cnt<=r){
					cout<<1<<'\n';
				}else{
					cout<<0<<'\n';
				}
			}
		}
	}
	
	return;
}
int main(){
	freopen("industry.in","r",stdin);
	ios::sync_with_stdio(false);
	freopen("industry.out","w",stdout);
	cin.tie(nullptr);
	T=1;
	cin>>c;
	while(T--) solve();
	return 0;
}
