#include <bits/stdc++.h>
using namespace std;
using ll=long long;
constexpr ll N=3010;
namespace sub1{
	ll n,K;
	string a;
	void solve(){
		cin>>n>>K>>a;
		for(ll i=n;i<=15;i++){
			for(ll j=0;j<(1ll<<i);j++){
				string b;
				for(ll k=0;k<i;k++){
					b.push_back((j>>k&1)+'0');
				}
				ll ok=0,c=0;
				for(ll l=0;l<i;l++){
					for(ll r=l;r<i;r++){
						if(a==b.substr(l,r-l+1)){
							ok=1;
						}
						if(a>b.substr(l,r-l+1)){
							c++;
						}
					}
				}
				if(ok&&c==K){
					cout<<b<<"\n";
					return;
				}
			}
		}
		cout<<"Impossible\n";
	}
}
namespace sub2{
	ll n,K;
	string a;
	bitset<N> f[N][2];
	ll F(ll m){
		if(m<n){
			return m*(m+1)/2;
		}
		return (m+(m-n+2))*(n-1)/2;
	}
	void solve(){
		cin>>n>>K>>a;
		if(n*(n+1)/2-1>K){
			cout<<"Impossible\n";
			return;
		}
		if(n==2){
			for(ll i=1;i<=K;i++){
				cout<<"0";
			}
			cout<<"\n";
			return;
		}
		for(ll i=1;i<=N-10;i++){
			f[i][0].reset();
			f[i][1].reset();
			ll w=F(i);
			if(w<=K){
				f[i][0][w]=1;
				if(i>=n){
					f[i][1][w]=1;
				}
			}
			for(ll j=2;j<i;j++){
				ll w=F(j-1);
				if(w>K){
					break;
				}
				f[i][0]|=f[i-j][0]<<w;
				f[i][1]|=f[i-j][j<n]<<w;
			}
			if(f[i][1][K]){
				ll x=i,o=1,y=K;
				string ans;
				while(1){
					ll w=F(x);
					if(w==y&&(!o||x>=n)){
						for(ll j=1;j<=x;j++){
							ans.push_back('0');
						}
						break;
					}
					for(ll j=2;j<x;j++){
						ll w=F(j-1);
						if(w>y){
							break;
						}
						if(!o&&f[x-j][0][y-w]){
							x-=j;
							y-=w;
							for(ll k=1;k<j;k++){
								ans.push_back('0');
							}
							ans.push_back('1');
							break;
						}
						if(o&&f[x-j][j<n][y-w]){
							x-=j;
							o=(j<n);
							y-=w;
							for(ll k=1;k<j;k++){
								ans.push_back('0');
							}
							ans.push_back('1');
							break;
						}
					}
				}
				reverse(ans.begin(),ans.end());
				cout<<ans<<"\n";
				return;
			}
		}
		cout<<"Impossible\n";
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	ll op,T;
	cin>>op>>T;
	while(T--){
		if(1<=op&&op<=3){
			sub1::solve();
		}
		else if(4<=op&&op<=6){
			sub2::solve();
		}
	}
	return 0;
}