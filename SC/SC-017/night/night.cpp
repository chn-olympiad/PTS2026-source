#include <bits/stdc++.h>
using namespace std;
using ll=long long;
template<typename T>
ll SZ(const T &a){
	return a.size();
}
constexpr ll N=260;
namespace sub1{
	ll n,m,a[N],b[N];
	void solve(){
		cin>>n>>m;
		for(ll i=1;i<=n;i++){
			cin>>a[i];
		}
		for(ll i=1;i<=m;i++){
			cin>>b[i];
		}
		for(ll i=0;i<(1ll<<(n-m));i++){
			deque<ll> q;
			for(ll j=1;j<=n;j++){
				q.push_back(a[j]);
			}
			for(ll j=0;j<n-m;j++){
				if(i>>j&1){
					ll x=q.back();
					q.pop_back();
					ll y=q.back();
					q.pop_back();
					q.push_front(x^y);
				}
				else{
					ll x=q.front();
					q.pop_front();
					ll y=q.front();
					q.pop_front();
					q.push_back(x^y);
				}
			}
			ll ok=1;
			for(ll j=0;j<m;j++){
				if(q[j]!=b[j+1]){
					ok=0;
					break;
				}
			}
			if(ok){
				cout<<"Yes\n";
				for(ll j=0;j<n-m;j++){
					cout<<1+(i>>j&1)<<" ";
				}
				cout<<"\n";
				return;
			}
		}
		cout<<"No\n";
	}
}
namespace sub2{
	ll n,m,a[N],b[N],s[N];
	void solve(){
		cin>>n>>m;
		for(ll i=1;i<=n;i++){
			cin>>a[i];
			s[i]=s[i-1]^a[i];
		}
		for(ll i=1;i<=m;i++){
			cin>>b[i];
		}
		if(m==1){
			if(s[n]!=(b[1]^b[2])){
				cout<<"No\n";
				return;
			}
			cout<<"Yes\n";
			for(ll i=1;i<=n-m;i++){
				cout<<"1 ";
			}
			cout<<"\n";
			return;
		}
		vector<ll> ans;
		for(ll l=1;l<=n;l++){
			for(ll r=l;r<=n;r++){
				if((s[r]^s[l-1])==b[1]||(s[r]^s[l-1])==b[2]){
					ans.clear();
					deque<ll> q;
					ll c1=l-1,c2=n-r;
					for(ll i=1;i<=n;i++){
						q.push_back(a[i]);
					}
					while(c1>=2||c2>=2){
						if(c1>=2){
							ans.push_back(1);
							ll x=q.front();
							q.pop_front();
							ll y=q.front();
							q.pop_front();
							q.push_back(x^y);
							c1-=2;
							c2++;
						}
						else{
							ans.push_back(2);
							ll x=q.back();
							q.pop_back();
							ll y=q.back();
							q.pop_back();
							q.push_front(x^y);
							c2-=2;
							c1++;
						}
					}
					if(c1+c2==1){
						if(c1==1){
							c1=0;
							c2=r-l+1;
						}
						else{
							c2=0;
							c1=r-l+1;
						}
						while(c1>=2||c2>=2){
							if(c1>=2){
								ans.push_back(1);
								ll x=q.front();
								q.pop_front();
								ll y=q.front();
								q.pop_front();
								q.push_back(x^y);
								c1-=2;
								c2++;
							}
							else{
								ans.push_back(2);
								ll x=q.back();
								q.pop_back();
								ll y=q.back();
								q.pop_back();
								q.push_front(x^y);
								c2-=2;
								c1++;
							}
						}
						if(c1+c2==1&&q[0]==b[1]&&q[1]==b[2]){
							cout<<"Yes\n";
							for(ll i:ans){
								cout<<i<<" ";
							}
							cout<<"\n";
							return;
						}
					}
				}
			}
		}
		cout<<"No\n";
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	ll op,T;
	cin>>op>>T;
	while(T--){
		if(1<=op&&op<=2){
			sub1::solve();
		}
		else if(3<=op&&op<=6){
			sub2::solve();
		}
	}
	return 0;
}