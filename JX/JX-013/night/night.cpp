#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pll pair<ll,ll>
#define mkp make_pair
#define A first
#define B second
using namespace std;
const int N=1e5+10,mod=998244353;
ll c,t,n,m,a[N],b[N];
vector<ll> p;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(c==1||c==2){
			bool f=0;
		for(int i=0;i<1<<(n-m);i++){
			p.clear();
			for(int j=1;j<=n;j++){
				p.push_back(a[j]);
			}
			for(int j=0;j<n-m;j++){
				if(i&(1<<j)){
					ll res=p[n-j-1]^p[n-j-2];
					p.erase(p.begin()+n-j-2);
					p.erase(p.begin()+n-j-2);
					p.insert(p.begin(),res);
				}
				else{
					p.push_back(p[0]^p[1]);
					p.erase(p.begin());
					p.erase(p.begin());
				}
			}
			bool flag=0;
			for(int j=1;j<=m;j++){
				if(p[j-1]!=b[j]){
					if(i==1){
						cout<<p[j-1]<<endl;
					}
					flag=1;
					break;
				}
			}
			if(!flag){
				cout<<"Yes"<<'\n';
				for(int j=0;j<n-m;j++){
					if(i&(1<<j)){
						cout<<2<<' ';
					}
					else{
						cout<<1<<' ';
					}
				}
				cout<<'\n';
				f=1;
				break;
			}
		}
		if(!f) cout<<"No"<<'\n';
		}
		else cout<<"Yes"<<'\n';
	}
	return 0;
}
