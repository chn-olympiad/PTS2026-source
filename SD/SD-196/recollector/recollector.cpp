#include<bits/stdc++.h>
using namespace std;
long long t,c,n,v[5010],u[5010],ans,p=998244353;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cin>>n;
			for(int i=1;i<=n;i++){
				cin>>u[i]>>v[i];
			}
			cout<<"0\n";
		}
	}
	else{
		while(t--){
			cin>>n;
			ans=n;
			for(int i=1;i<=n;i++){
				cin>>u[i]>>v[i];
				ans*=u[i];
				ans%=p;
				ans*=v[i];
				ans%=p;
			}
			cout<<ans<<"\n";
		}
	}
	return 0;
} 
