#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pll pair<ll,ll>
#define mkp make_pair
#define A first
#define B second
using namespace std;
const int N=5e3+10,mod=998244353;
ll qpow(ll a,ll b){
	ll ans=1,base=a;
	while(b){
		if(b&1) ans*=base,ans%=mod;
		base*=base;
		base%=mod;
		b>>=1;
	}
	return ans;
}
ll c,t,n,x,y,ans[N],inv[N],v[N],anss;
vector<ll> a[N];
vector<pll> b[N];
void dfs(ll now,ll fa){
	
	ll n1=a[now].size();
	if(n1==1){
		b[now].push_back(mkp(1,1));
		return ;
	}
	if(now==1) n1++;
	for(int i=0;i<n1-1;i++){
		if(a[now][i]==fa){
			swap(a[now][i],a[now][n1-1]);
		}
		dfs(a[now][i],now);
	}
	b[now].push_back(mkp(1,0));
	for(int i=0;i<n1-1;i++){
		ll v=a[now][i];
		ll siz=b[now].size();
		ll n2=b[v].size();
		for(int j=1;j<n2;j++){
			for(int k=0;k<siz;k++){
				pll ww;
				ww.first=b[v][j].first*b[now][k].first%mod;
				ww.second=b[v][j].second+b[now][k].second;
				b[now].push_back(ww);
			}
		}
		for(int k=0;k<siz;k++){
			b[now][k].first=b[v][0].first*b[now][k].first%mod;
			b[now][k].second+=b[v][0].second;
		}
	}
	ll n3=b[now].size();
	for(int i=0;i<n3;i++){
		ll sum=1;
		for(int j=0;j<n1-1;j++){
			ll v=a[now][j];
			ll n2=b[v].size();
			ans[v]+=(b[now][i].second-b[v][i/sum%n2].second)*b[now][i].first%mod*inv[b[now][i].second]%mod;
			sum*=b[v].size();
		}
	}
}
void cc(ll now){
	ll n1=a[now].size();
	if(now==1) n1++;
	anss+=ans[now];
	anss%=mod;
	for(int i=0;i<n1-1;i++){
		ans[a[now][i]]+=ans[now];
		ans[a[now][i]]%=mod;
		cc(a[now][i]);
	}
}
int main(){
	freopen("biao.in","r",stdin);
	freopen("biao.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	for(int i=2;i<=5e3;i++){
			v[i]=v[i-1]*i%mod;
		}
		inv[5000]=qpow(v[5000],mod-2);
		for(int i=5e3-1;i>=1;i--){
			inv[i]=inv[i+1]*(i+1)%mod;
		}
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			a[i].clear();
			b[i].clear();
		}
		memset(ans,0,sizeof(ans));
		anss=0;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			a[x].push_back(y);
			a[y].push_back(x);
		}
		dfs(1,0);
		cc(1);
		cout<<anss<<endl;
	}
	return 0;
}
