#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define mkp make_pair
#define pub push_back
#define all(x) x.begin(),x.end()
#define Cl(x) memset(x,0,sizeof(x))
const int DC=1;
const ll mod=998244353;
const int N=0;
ll qpow(ll a,ll b){ll r=1;for(;b;b>>=1,a=a*a%mod)if(b&1)r=r*a%mod;return r;}

int cid;
int n;
ll inv[5005];
vector<int>v[5005];
int sz[5005];
vector<ll>f[5005];
vector<ll> operator*(const vector<ll>&a,const vector<ll>&b){
	vector<__int128>tmp(a.size()+b.size()-1);
	vector<ll>ans(tmp.size());
	for(int i=0;i<a.size();i++)for(int j=0;j<b.size();j++)
		tmp[i+j]+=a[i]*b[j];
	for(int i=0;i<ans.size();i++)ans[i]=tmp[i]%mod;
	return ans;
}
vector<ll> operator/(const vector<ll>&a,const vector<ll>&b){
	vector<ll>ans(a.size()-b.size()+1);
	vector<__int128>ra(a.size());
	for(int i=0;i<a.size();i++)ra[i]=a[i];
	ll ib=qpow(b.back(),mod-2);
	for(int i=a.size()-b.size();~i;i--){
		ll coef=mod-ra[i+b.size()-1]%mod*ib%mod;
		for(int j=0;j<b.size();j++)ra[i+j]+=coef*b[j];
		ans[i]=mod-coef;
	}
	return ans;
}
ll res,ssz;
void dfs(int now,int fa){
	sz[now]=1;
	vector<ll>pf;
	pf.push_back(1);
	int L=0;
	for(auto i:v[now])if(i^fa){
		dfs(i,now);
		sz[now]+=sz[i];
		pf=pf*f[i];
		L=max(L,(int)f[i].size());
	}
	ssz+=sz[now]-1;
	if(!L){
		f[now].push_back(0);
		f[now].push_back(1);
		// cerr<<now<<": ";for(auto x:f[now])cerr<<x<<" ";cerr<<"\n";
		return;
	}
	f[now].resize(L+1);
	ll chk=0;
	for(auto i:v[now])if(i^fa){
		vector<ll>tmp=pf/f[i];
		// cerr<<now<<","<<i<<": ";for(auto x:tmp)cerr<<x<<" ";cerr<<"\n";
		for(int l=1;l<f[i].size();l++)if(f[i][l]){
			ll p=0;
			for(int j=0;j<tmp.size();j++)(p+=inv[j+l]*tmp[j])%=mod;
			p=p*l%mod*f[i][l]%mod;
			// chk+=p;
			f[now][l+1]+=p;
			(res+=p*sz[i])%=mod;
			// cerr<<now<<","<<i<<","<<l<<": "<<p<<" "<<sz[i]<<"\n";
		}
	}
	chk%=mod;
	for(int i=0;i<=L;i++)f[now][i]%=mod;
	// cerr<<now<<","<<chk<<": ";for(auto x:f[now])cerr<<x<<" ";cerr<<"\n";
}

void __INIT__(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
void __SOLVE__(){
	cin>>n;
	for(int i=1;i<=n;i++)v[i].clear(),f[i].clear();
	inv[1]=1;
	for(int i=2;i<=n;i++)inv[i]=mod-(mod/i)*inv[mod%i]%mod;
	Cl(sz);
	res=ssz=0;
	for(int i=1,x,y;i<n;i++){
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	dfs(1,1);
	cout<<(ssz+mod-res)%mod<<"\n";
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	__INIT__();
	int T;DC?cin>>cid>>T,1:T=1;
	for(int i=1;i<=T;i++)__SOLVE__();
	return 0;
}