
#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int maxn=5e3+10;
const int mod=998244353;
inline ll qpow(ll x,ll y){
	ll r=1;
	while(y){
		if(y&1) r=r*x%mod;
		x=x*x%mod;
		y>>=1;
	}
	return r;
}
int n,m,a[maxn],b[maxn];
deque<int> q;
inline void sol(){
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	int k=n-m;
	for(int i=0;i<1<<k;i++){
		while(q.size()) q.pop_front();
		for(int j=1;j<=n;j++) q.push_back(a[j]);
		for(int j=0;j<k;j++){
			if(i>>j&1){
				int x=q.front();q.pop_front();
				x^=q.front();q.pop_front();
				q.push_back(x);
			}
			else{
				int x=q.back();q.pop_back();
				x^=q.back();q.pop_back();
				q.push_front(x);
			}
		}
		bool f=1;
		for(int j=1;j<=m;j++){
			if(b[j]^q.front()) f=0;
			q.pop_front();
		}
		if(f){
			cout<<"Yes"<<endl;
			for(int j=0;j<k;j++)
				cout<<(!(i>>j&1))+1<<' ';
			cout<<endl;
			
			return;
		}
	}
	cout<<"No"<<endl;
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;cin>>c>>t;
	while(t--) sol();
	return 0;
}
