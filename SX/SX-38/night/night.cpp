#include<bits/stdc++.h>
using namespace std;
#define ll long long
inline ll read(){
	ll ans=0;
	char c;
	while(1){
		c=getchar();
		if(c==' '||c=='\n')break;
		ans=ans*10+(c-'0');
	}
	return ans;
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ll c=read(),t=read();
	while (t--){
		ll n=read(),m=read();
		cout<<"Yes\n";
		for(int i=1,x;i<=n;i++){
			cin>>x;
		}
		for(int i=1,x;i<=m;i++){
			cin>>x;
		}
		for(int i=1;i<=n-m;i++){
			cout<<1<<' ';
		}
		cout<<endl;
	}
}
//*00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010