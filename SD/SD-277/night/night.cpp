#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[5010],b[5010],aa[5010];

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(m==1){
			int x=a[1];
			for(int i=2;i<=n;i++){
				x^=a[i];
			}
			if(x==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					cout<<1<<" ";
				}
				cout<<"\n";
			}else{
				cout<<"No\n";
			}
			continue;
		}
		if(n==m){
			int f=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]) f=0;
			}
			if(f){
				cout<<"Yes\n\n";
			}else{
				cout<<"No\n";
			}
			continue;
		}
		int f=1;
		for(int i=0;i<(1<<(n-m));i++){
			for(int j=n+1;j<=2*n;j++){
				aa[j]=a[j-n];
			}
			int l=n+1,r=2*n;
			for(int j=0;j<n-m;j++){
				if(i&(1<<j)){
					int p=aa[l]^aa[l+1];
					l+=2;
					aa[++r]=p;
				}else{
					int p=aa[r]^aa[r-1];
					r-=2;
					aa[--l]=p;
				}	
			}
			int ff=1;
			for(int j=l,jj=1;j<=r;j++,jj++){
				if(aa[j]!=b[jj]) ff=0;
//				cout<<aa[j]<<" ";
			}
//			cout<<"\n";
			if(ff){
				cout<<"Yes\n";
				for(int j=0;j<n-m;j++){
					if(i&(1<<j)){
						cout<<1<<" ";
					}else{
						cout<<2<<" ";
					}
				}
				f=0;
				cout<<"\n";
				break;
			}
		}
		if(f){
			cout<<"No\n";
		}
	}
	return 0;
}

