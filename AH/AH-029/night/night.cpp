#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll C,t,n,m,i,j,a[255],b[255],c[255],l,r,x,y;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>C>>t;
	while(t--){
		cin>>n>>m;
		for(i=1;i<=n;i++){
			cin>>a[i];
			c[i]=a[i]^c[i-1];
		}
		for(i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			if(c[n]==b[1]){
				cout<<"Yes\n";
				for(i=1;i<=n-m;i++)cout<<1<<' ';
				cout<<"\n";
			}
			else cout<<"No\n";
		}
		else if(m==2){
			for(i=1;i<=n;i++){
				for(j=i;j<=n;j++){
					x=c[j]^c[i-1];
					y=c[n]^x;
					if(x==b[1]&&y==b[2]||x==b[2]&&y==b[1]){
						cout<<"Yes\n\n";
						break;
					}
				}
				if(j<=n)break;
			}
			if(i>n)cout<<"No\n";
		}
	}
}
