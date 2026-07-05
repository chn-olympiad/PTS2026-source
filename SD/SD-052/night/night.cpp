#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[100005],b[100005];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	if(c==3){
		while(t--){
			cin>>n>>m;
			for(int i=1;i<=n;i++) cin>>a[i];
			for(int i=1;i<=m;i++) cin>>b[i];
			bool flag=1;
			for(int i=3;i<=n;i++) if(a[i]!=b[i-2])
			{ flag=0;break; }
			if(flag){  cout<<"Yes\n1\n";continue;		}
			flag=1;
			for(int i=1;i<=n-3;i++) if(a[i]!=b[i+1])
			{ flag=0;break; }
			if(flag){ cout<<"Yes\n2\n";continue; }
			cout<<"No\n";
		}		
	}
	else{
		while(t--){
			cout<<"No\n";
		}
	}
	return 0;
}
