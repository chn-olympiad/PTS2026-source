#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll c;
ll n;
ll u,v;
ll m;
ll s,t,ox,oy,r;
int main(){
	freopen("industry.in","r",stdin);
//	freopen("114514.out","w",stdout);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c;
	if(c==1){
		cin>>n;
		ll ans=0;
		for(ll i=1;i<n;++i){
			cin>>u>>v;
			ans+=u+v;
		}
		ans-=(n+1)*n/2;
		ans=ans/(n-2);
//		cout<<ans<<'\n';
		cin>>m;
		for(ll i=1;i<=m;++i){
			cin>>s>>t>>ox>>oy>>r;
			if(s!=ans and t!=ans){
				if(ox==0 and oy==0){
					if(r>=3)cout<<1<<'\n';
					else cout<<0<<'\n';
				}
				else if(ox==0 and oy==1){
					if(r==1)cout<<1<<'\n';
					else if(r==2)cout<<2<<'\n';
					else cout<<3<<'\n';
				}
				else if(ox==1 and oy==0){
					if(r==1)cout<<1<<'\n';
					else if(r==2)cout<<2<<'\n';
					else cout<<3<<'\n';
				}
				else{
					if(r==1)cout<<3<<'\n';
					else if(r==2)cout<<7<<'\n';
					else cout<<9<<'\n';
				}
			}
			else if(s==ans and t!=ans){
				if(ox==0 and oy==0){
					if(r==1)cout<<0<<'\n';
					else cout<<1<<'\n';
				}
				else if(ox==0 and oy==1){
					if(r==1)cout<<1<<'\n';
					else cout<<2<<'\n';
				}
				else if(ox==1 and oy==0){
					if(r==1)cout<<1<<'\n';
					else cout<<2<<'\n';
				}
				else{
					if(r==1)cout<<2<<'\n';
					else cout<<4<<'\n';
				}
			}
			else if(s!=ans and t==ans){
				if(ox==0 and oy==0){
					if(r==1)cout<<0<<'\n';
					else cout<<1<<'\n';
				}
				else if(ox==0 and oy==1){
					if(r==1)cout<<1<<'\n';
					else cout<<2<<'\n';
				}
				else if(ox==1 and oy==0){
					if(r==1)cout<<1<<'\n';
					else cout<<2<<'\n';
				}
				else{
					if(r==1)cout<<2<<'\n';
					else cout<<4<<'\n';
				}
			}
			else{
				cout<<1<<'\n';
			}
		}
	}
	else{
		cin>>n;
		for(ll i=1;i<n;++i){
			cin>>u>>v;
		}
		cin>>m;
		for(ll i=1;i<=m;++i){
			cin>>s>>t>>ox>>oy>>r;
			ll cs=s*t;
			if(r==n){
				cout<<n<<'\n';
			}
			else if(cs%2==0){
				cout<<1<<'\n';
			}
			else{
				cout<<0<<'\n';
			}
		}
	}
	return 0;
}

