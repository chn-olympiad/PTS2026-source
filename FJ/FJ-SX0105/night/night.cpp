#include<bits/stdc++.h>
using namespace std;
int n,m,t,c,a[255],b[255];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		cin>>a[1];
		for(int i=2;i<=n;i++){
			cin>>a[i];
			a[1]^=a[i];
		}
		for(int i=1;i<=m;i++)cin>>b[i];
		if(a[1]==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<1<<" ";
			cout<<endl;
		}
		else cout<<"No\n";
	}
	fclose(stdin);fclose(stdout);
    return 0;
}
