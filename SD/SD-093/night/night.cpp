#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define pb(x) push_back(x)
using namespace std;
mt19937_64 rd(time(0));
const ll N=1e5+5;
ll n,a[N],b[N],c[N],m,cc,T;
bool solve(){
	deque<ll> q;q.clear();
	for(int i=1;i<=n;i++)q.pb(a[i]);
	for(int i=1;i<=n-m;i++){
		if(c[i]==1){
			ll x=q.front();q.pop_front();
			x^=q.front();q.pop_front();
			q.pb(x);
		}
		else{
			c[i]=2;
			ll x=q.back();q.pop_back();
			x^=q.back();q.pop_back();
			q.push_front(x);
		}
	}
	for(int i=1;i<=m;i++){
		ll x=q.front();q.pop_front();
		if(x!=b[i])return 0;
	}
	return 1;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>cc>>T;
	if(cc==3){
		while(T--){
			cin>>n>>m;ll now=0;
			for(int i=1,x;i<=n;i++)cin>>x,now^=x;
			ll y;cin>>y;
			if(now==y){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)cout<<1<<' ';
			}
			else cout<<"No";
			cout<<endl;
		}
		return 0;
	}
	if(cc<=2){
		while(T--){
			cin>>n>>m;ll bo=0;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int j=1;j<=m;j++)cin>>b[j];
			for(int i=0;i<(1<<(n-m));i++){
				for(int j=0;j<n-m;j++)c[j+1]=(i>>j)&1;
				if(solve()){
					cout<<"Yes"<<endl;
					for(int j=1;j<=n-m;j++)cout<<c[j]<<' ';bo=1;break;
				}
			}
			if(!bo)cout<<"No";
			cout<<endl;
		}
		return 0;
	}
	
	return 0;
}

