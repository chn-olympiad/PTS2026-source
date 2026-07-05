#include<bits/stdc++.h>
#define pb emplace_back
using namespace std;
typedef long long ll;
const ll maxn=5007,p=998244353,ee=1e18;
ll cid,n,k;
string s;
namespace T1{
string t;
bool check(ll m){
	ll f=0;
	for(ll i=0;i<=m-n;i++)if(t.substr(i,n)==s) f=1;
	if(!f) return 0;
	ll cnt=0;
	string tt;
	for(ll l=0;l<m;l++)for(ll r=l;r<m;r++){
		tt=t.substr(l,r-l+1);
		if(tt<s) cnt++;
	}
	return cnt==k;
}
void solve(void){
	for(ll L=n;L<=15;L++){
		for(ll S=0;S<(1<<L);S++){
			t.clear();
			for(ll i=1;i<=L;i++){
				t.push_back('0'+(S>>(i-1)&1));
			}
			if(check(L)){
				cout<<t<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
}
namespace T2{
ll f[2007][2007],w[2007],v[2007],to[2007][2007];
void solve(void){
	if(n==1) return cout<<"Impossible\n",void();
	for(ll x=1;x<=k;x++){
		v[x]=x+1;
		if(x<n) w[x]=x*(x+1)/2;
		else w[x]=(x-n+1)*(n-1)+n*(n-1)/2;
		//cout<<x<<" "<<w[x]<<"\n";
	}
	if(w[n]>k) return cout<<"Impossible\n",void();
	memset(f,0x3f,sizeof(f));
	f[0][0]=0,to[0][0]=-1;
	for(ll i=1;i<=k;i++){
		for(ll j=0;j<=k;j++){
			f[i][j]=f[i-1][j];
			to[i][j]=to[i-1][j];
		}
		for(ll j=0;j<=k;j++){
			if(j<w[i]) continue;
			if(f[i][j]>f[i][j-w[i]]+v[i]){
				f[i][j]=f[i][j-w[i]]+v[i];
				to[i][j]=i;
			}
		}
	}
	if(f[k][k]>=ee) return cout<<"Impossible\n",void();
	if(to[k][k]<n) return cout<<"Impossible\n",void();
	for(ll u=to[k][k],x=k,y=k;;){
		//cout<<u<<" "<<w[u]<<" "<<x<<" "<<y<<"\n";
		for(ll i=1;i<=u;i++) cout<<"0";
		y-=w[u],x=u;
		u=to[x][y];
		if(u!=-1) cout<<"1";
		else break;
	}
	cout<<"\n";
}
}
void solve(void){
	cin>>n>>k>>s;
	if(cid<=3) T1::solve();
	else if(cid<=6) T2::solve();
}
int main(void){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	ll T=1; cin>>cid>>T;
	for(;T--;) solve();
	return 0;
}