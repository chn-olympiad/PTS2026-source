#include<bits/stdc++.h>
using namespace std;
using ui=unsigned int;
using ll=long long;
using ull=unsigned long long;
using i128=__int128;
using u128=__uint128_t;
using pii=pair<int,int>;
#define fi first
#define se second
constexpr int N=255,mod=998244353;
inline ll add(ll x,ll y){return (x+=y)>=mod&&(x-=mod),x;}
inline ll Add(ll &x,ll y){return x=add(x,y);}
inline ll sub(ll x,ll y){return (x-=y)<0&&(x+=mod),x;}
inline ll Sub(ll &x,ll y){return x=sub(x,y);}
inline ll qpow(ll a,ll b){
	ll res=1;
	for(;b;b>>=1,a=a*a%mod)
		if(b&1)res=res*a%mod;
	return res;
}
int n,m,a[N],b[N],c[N*3];vector<int> step;
inline bool dfs(int l,int r){
	if(r-l+1==m){
		for(int i=l;i<=r;i++)
			if(c[i]!=b[i-l+1])
				return false;
		cout<<"Yes\n";
		for(int i=0;i<(int)step.size();i++){
			cout<<step[i];
			if(i<(int)step.size()-1)
				cout<<' ';
		}
		cout<<'\n';
		return true;
	}
	int tmp;
	tmp=c[l]^c[l+1];
	swap(c[r+1],tmp),step.emplace_back(1);
	if(dfs(l+2,r+1))return true;
	swap(c[r+1],tmp),step.pop_back();
	tmp=c[r]^c[r-1];
	swap(c[l-1],tmp),step.emplace_back(2);
	if(dfs(l-1,r-2))return true;
	swap(c[l-1],tmp),step.pop_back();
	return false;
}
void Solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i],c[i+n]=a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1){
		int xs=0;
		for(int i=1;i<=n;i++)xs^=a[i];
		if(xs!=b[1])
			cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				cout<<1;
				if(i<n-m)cout<<' ';
			}
			cout<<'\n';
		}
	}
	else if(n<=16){
		step.clear();
		if(dfs(n+1,n<<1))return;
		cout<<"No\n";
	}
	else
		cout<<"No\n";
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int _id,_Test;cin>>_id>>_Test;
	while(_Test--)Solve();
	return 0;
}
