#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=2e5+20;
ll m,n;
ll a[N],b[N],aa[N];
ll l,r;
int mian(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		aa[i+n]=a[i];
	}
	l=1+n,r=n+n;
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	if(n<=16){
		ll tmp=n-m;
		for(int o=0;o<(1<<tmp);o++){
			l=1+n,r=n+n;
			for(int i=1;i<=n;i++){
				aa[i+n]=a[i];
			}
			for(int i=1;i<=tmp;i++){
				if(o&(1<<(i-1))){
					aa[++r]=aa[l]^aa[l+1];
					l+=2;
				}
				else{
					aa[--l]=aa[r]^aa[r-1];
					r-=2; 
				}
			}
			bool fl=1;
			for(int i=l,ii=1;i<=r;i++,ii++){
				if(aa[i]!=b[ii]){
	//				cout<<"!";
					fl=0;
					break;
				} 
			}
	
			if(fl){
	//			cout<<fl<<'\n';
				cout<<"Yes\n";
				for(int i=1;i<=tmp;i++){
					if(o&(1<<(i-1))) cout<<"1 ";
					else cout<<"2 ";
				} 
				cout<<'\n';
				return 0;
			}
		}
		cout<<"No\n";
	}
	else{
		ll xorans=0;
		for(int i=1;i<=n;i++){
			xorans^=a[i];
		}
		if(xorans==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++){
				cout<<"1 ";
			}
			cout<<'\n';
		}
		else{
			cout<<"No\n";
		}
	}
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ll c,t;
	cin>>c>>t;
	while(t--){
		mian();
	}
	return 0;
}
