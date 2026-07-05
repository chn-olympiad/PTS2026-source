#include<bits/stdc++.h>
using namespace std;
long long c,T,n,m,a[300],b[300],x,y;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m,x=y=1;
		for(int i=1;i<=n;i++) cin>>a[i],x^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],y^=b[i];
		if(x!=y) cout<<"No"<<endl;
		else{
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			cout<<endl;
		}
	}
	return 0;
}
