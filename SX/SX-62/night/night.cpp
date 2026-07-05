#include<bits/stdc++.h>
using namespace std;
long long a[300],b[300];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		memset(a,0,sizeof(a));
		memset(b,0,sizeof(b));
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		sort(a+1,a+1+n);
		sort(b+1,b+1+m);
		long long A=a[1],B=b[1];
		for(int i=1;i<=n;i++)A|=a[i];
		for(int i=1;i<=m;i++)B|=b[i];
		if(A==B){
			cout<<"Yes"<<endl;
		}else{
			cout<<"No"<<endl;
		}
	}
}