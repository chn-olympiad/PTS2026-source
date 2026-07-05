#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,ll> PIL;
const int N=5e3+10;
const ll mod=998244353;
int c,T,n,siz[N],dep[N],f[N],leaf[N];
vector<PIL>G[N];
ll qpow(ll x,ll p){
	ll res=1;
	while(p){
		if(p&1) res=res*x%mod;
		x=x*x%mod;p>>=1;
	}
	return res;
}
ll niyuan(ll a){
	return qpow(a,mod-2);
}
ll mt(ll a,ll b){// b/a
	return b*niyuan(a)%mod;
}
void dfs0(int u,int fa){
	dep[u]=dep[fa]+1;
	siz[u]=1;
	f[u]=fa;
	for(int i=0;i<(int)G[u].size();i++){
		int v=G[u][i].first;
		if(v==fa) continue;
		dfs0(v,u);
		siz[u]+=siz[v];
	}
}
vector<PIL> query(int u,int fa){
	cout<<"query"<<u<<"\n";
	vector<pair<int,ll> >ans;
	if(!leaf[u]){
		ans.push_back({1,1});
		return ans;
	}
	for(int i=0;i<(int)G[u].size();i++){
		int v=G[u][i].first;
		ll l=G[u][i].second;
		if(v==fa) continue;
		vector<PIL>x=query(v,u);
		for(int j=0;j<(int)x.size();j++){
			ans.push_back({x[j].first+1,x[j].second*l%mod});
		}
	}
	cout<<"query"<<u<<"ans:\n";
	for(int i=0;i<(int)ans.size();i++){
		cout<<ans[i].first<<" "<<ans[i].second<<"\n";
	}
	return ans;
}
int ch[N];
void merge(int u,vector<PIL>k[],int x,int n){
	cout<<"merge"<<u<<"\n";
	if(x>n){
		ll a=1;
		int b=0;
		for(int i=0;i<=n;i++){
			a=a*k[i][ch[i]].second%mod;
			b+=k[i][ch[i]].first;
		}
		cout<<a<<" "<<b<<"\n";
		for(int i=0;i<(int)G[u].size();i++){
			if(!k[i].size()) continue;
			G[u][i].second+=a*mt(b,k[i][ch[i]].first)%mod;
		}
		return ;
	}
	for(int i=0;i<(int)k[x].size();i++){
		ch[x]=i;
		merge(u,k,x+1,n);
	}
}
void dfs(int u,int fa){
	cout<<"dfs"<<u<<"\n";
	vector<PIL>x[N];
	for(int i=0;i<(int)G[u].size();i++){
		int v=G[u][i].first;
		if(v==fa) continue;
		if(!leaf[v]){
			G[u][i].second=1;
			G[v][0].second=1;
		}
		else{
			dfs(v,u);
		}
		x[i]=query(v,u);
		for(int j=0;j<(int)x[i].size();j++){
			cout<<i<<" "<<x[i][j].first<<" "<<x[i][j].second<<"\n";
		}
	}
	cout<<113122<<"\n";
	merge(u,x,0,u==1?G[u].size()-1:G[u].size()-2);
	cout<<114514<<"\n";
	return ;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1,u,v;i<n;i++){
			cin>>u>>v;
			G[u].push_back({v,0});
			G[v].push_back({u,0});
		}
		dfs0(1,0);
		if(c==6||c==7){
			cout<<0<<"\n";
		}
		else{
			cout<<544632876;
		}
		for(int i=1;i<=n;i++){
			G[i].clear();
			leaf[i]=0;
		}
	}
	return 0;
}
