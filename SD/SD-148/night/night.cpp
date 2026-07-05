#include<bits/stdc++.h>
using namespace std;
using ll = long long;
int c,T;
int n,m;
int a[505],b[505],t[505]; 
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i];
	for(int i=1;i<=m;i++)cin>>b[i];
	if(m==1){
		ll res=0;
		for(int i=1;i<=n;i++)res^=a[i];
		if(res==b[1]){
			cout<<"Yes"<<endl;
			for(int i=1;i<n;i++)cout<<1<<" ";
			cout<<endl;
		}else{
			cout<<"No"<<endl;
		}
		return;
	}
	if(n<=20&&m<=20){
		for(int s=0;s<(1<<(n-m));s++){
			for(int i=n+1;i<=n+n;i++)t[i]=a[i-n];
			int l=n+1,r=2*n;
			for(int i=0;i<n-m;i++){
				if(s&(1<<i)){//2
					r-=2;
					t[--l]=t[r+1]^t[r+2];
				}else{//1
					l+=2;
					t[++r]=t[l-1]^t[l-2]; 
				}
			}
			bool flg=1;
			for(int i=1;i<=m;i++){
				flg&=(t[l+i-1]==b[i]);
			}
			if(flg){
				cout<<"Yes"<<endl;
				for(int i=0;i<n-m;i++){
					if(s&(1<<i))cout<<2<<" ";
					else cout<<1<<" ";
				}
				cout<<endl;
				return;
			}
		}
		cout<<"No"<<endl;
		return;
	}
	if(c<=16){
		if((n-m)%4!=0)cout<<"No"<<endl;
		else {
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)cout<<1<<" ";
			cout<<endl;
		}
		return;
	}
	int xr=0;
	for(int i=1;i<=n;i++)xr^=a[i];
	for(int i=1;i<=m;i++)xr^=b[i];
	if(xr==0){
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++)cout<<1<<" ";
		cout<<endl;
	}else{
		cout<<"No"<<endl;
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--)solve();
	return 0;
}
