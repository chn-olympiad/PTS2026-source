#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=5010,M=1e4+10,mod=998244353;
ll n,idx=0,e[M],ne[M],h[N],ans=0,inv[N];
ll din[N],st[N],sz[N],l[N];
ll qmi(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void add(ll a,ll b){
	e[idx]=b;
	ne[idx]=h[a];
	h[a]=idx++;
}
void ddfs(ll u,ll fa){
	sz[u]=1;
	for(ll i=h[u];~i;i=ne[i]){
		ll j=e[i];
		if(j==fa) continue;
		din[u]++;
		ddfs(j,u);
		sz[u]+=sz[j];
	}
}
pair<ll,ll> dfs1(ll u,ll fa){
	ll cnt=0,sum=0,tmp=1,ans=0;
	for(ll i=h[u];~i;i=ne[i]){
		ll j=e[i];
		if(j==fa) continue;
		cnt++;
		auto t=dfs1(j,u);
		if(cnt==st[u]){
			l[u]=l[j]+1;
			ans+=(sz[u]-sz[j]-1);
		}
		ans+=t.second;
		tmp=tmp*t.first%mod;
		sum+=l[j];
	}
	if(!cnt){
		l[u]=1;
		tmp=1;
	}else tmp=1ll*tmp*(l[u]-1)%mod*inv[sum]%mod;
	return {tmp,ans};
}
void dfs(ll u){
	if(u>n){
		auto t=dfs1(1,0);
		ans=(ans+t.first*t.second)%mod;
		return ;
	}
	if(din[u]==0){
		dfs(u+1);
	}
	for(ll i=1;i<=din[u];i++){
		st[u]=i;
		dfs(u+1);
	}
}
int main() {
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr),cout.tie(nullptr);
	ll C,T;
	cin>>C>>T;
	while(T--) {
		cin>>n;
		memset(h,-1,sizeof h);
		memset(din,0,sizeof din);
		idx=ans=0;
		bool flag=0;
		for(int i=n+1;i>=1;i--){
			inv[i]=qmi(i,mod-2);
		}
		for(ll i=1,a,b; i<n; i++) {
			cin>>a>>b;
			if(a!=i||b!=i+1) flag=1;
			add(a,b),add(b,a);
		}
		ddfs(1,0);
		if(C<=5){
			dfs(1);	
			cout<<ans<<"\n";
		}else if(!flag){
			cout<<"0\n";
		}
	}
}
//0 2
//5
//1 2
//1 3
//2 4
//2 5
//8
//1 2
//1 3
//2 4
//2 5
//2 6
//5 7
//3 8
//665496238
//549034400

