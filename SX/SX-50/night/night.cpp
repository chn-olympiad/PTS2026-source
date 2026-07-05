#include <bits/stdc++.h>
using namespace std;
constexpr int N=300;
using ll=long long;
int n=0,m=0;
ll a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(nullptr);cout.tie(nullptr);
	int C,T;cin>>C>>T;
	while(T--){
		for(int i=1;i<=n;++i){
			a[i]=0;
		}
		for(int i=1;i<=m;++i){
			b[i]=0;
		}
		cin>>n>>m;
		for(int i=1;i<=n;++i){
			cin>>a[i];
		}
		for(int i=1;i<=m;++i){
			cin>>b[i];
		}
		if(m==1){
			ll sum=0;
			for(int i=1;i<=n;++i)sum^=a[i];
			bool ok=(sum==b[1]);
			cout<<(ok?"Yes":"No")<<'\n';
			if(ok){
				for(int i=1;i<=n;++i){
					cout<<1<<' ';
				}
			}
			cout<<'\n';
		}
		else if(n==m){
			bool ok=1;
			for(int i=1;i<=n;++i){
				if(a[i]!=b[i]){
					ok=0;break;
				}
			}

			cout<<(ok?"Yes":"No")<<"\n";
		}
		else cout<<"No"<<'\n';
	}
	return 0;
}
