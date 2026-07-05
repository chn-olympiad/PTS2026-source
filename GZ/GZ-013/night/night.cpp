#include<bits/stdc++.h>
using namespace std;
using ll=long long;
constexpr int N=255;
ll c,T,n,m,xorsuma,xorsumb,ans[N],w[N],w2[N],xa[N],xb[N];
map<ll,ll>mp;
bool flag=0;
vector<ll> a,b;
void dfs(ll k){
	if(k==n-m+1){
		for(int i=0;i<m;i++){
			if(a[i]!=b[i])return;
		}
		cout<<"Yes\n";
		for(int i=1;i<=k-1;i++){
			cout<<ans[i]<<' ';
		}
		cout<<'\n';
		flag=1;
		return;
	}
	if(flag) return;
	w[k]=a.back();
	a.pop_back();
	w2[k]=a.back();
	a.pop_back();
	a.insert(a.begin(),w[k]^w2[k]);
	ans[k]=2;
	dfs(k+1);
	if(flag) return;
	a.erase(a.begin());
	a.push_back(w2[k]);
	a.push_back(w[k]);
	w[k]=a.front();
	a.erase(a.begin());
	w2[k]=a.front();
	a.erase(a.begin());
	a.push_back(w[k]^w2[k]);
	ans[k]=1;
	dfs(k+1);
	if(flag) return;
	a.pop_back();
	a.insert(a.begin(),w2[k]);
	a.insert(a.begin(),w[k]);
	return;
}
void solve(){
	cin>>n>>m;
	xorsuma=xorsumb=flag=0;
	a.clear();
	b.clear();
	memset(ans,0,sizeof(ans));
	for(int i=1;i<=n;i++){
		ll x;
		cin>>x;
		a.push_back(x);
		xorsuma^=x;
	}
	for(int i=1;i<=m;i++){
		ll x;
		cin>>x;
		b.push_back(x);
		xorsumb^=x;
	}
	if(xorsuma!=xorsumb){
		cout<<"No\n";
		return;
	}
	if(c<3){
		dfs(1);
		if(!flag) cout<<"No\n";
		return;
	}
	if(c==3){
		cout<<"Yes\n";
		for(int i=1;i<n;i++) cout<<"1 ";
		cout<<'\n';
		return;
	}else if(c<=6){
		for(int i=1;i<=n;i++){
			xa[i]=xa[i-1]^a[i];
			mp[xa[i]]=min(mp[xa[i]],i);
		}
		for(int i=n;i>=1;i--){
			xb[i]=xb[i-1]^a[i];
			if(mp[b[1]^xb[i]]<i){
				cout<<"Yes\n";
				flag=1;
			}
		}
		if(!flag) cout<<"No\n";
	}
	else{
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<'\n';
		return;
	}
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
