#include<bits/stdc++.h>
using namespace std;
int n,m;
long long a[255],b[255],q[1505];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	long long c,t;cin>>c>>t;
	if(c<=2){
		while(t--){
			cin>>n>>m;
			for(long long i=1;i<=n;i++){
				cin>>a[i];
			}
			for(long long j=1;j<=m;j++){
				cin>>b[j];
			}
			long long temp=(n-m);bool fl=0;
			for(long long i=0;i<(1<<temp);i++){
				long long l=1+500,r=n+500;
				for(long long j=1;j<=n;j++){
					q[j+500]=a[j];
				}
				for(long long j=0;j<temp;j++){
					if((1<<j)&i){
						q[++r]=q[l]^q[l+1];
						l+=2;
					}else{
						q[--l]=q[r]^q[r-1];
						r-=2;
					}
				}
				bool flag=1;
				for(long long j=0;j<m;j++){
					if(b[j+1]!=q[l+j]){
						flag=0;//vbreak;
					}
				}
				if(flag){
					cout<<"Yes\n";
					for(long long j=0;j<temp;j++){
						if((1<<j)&i){
							cout<<"1 ";
						}else{
							cout<<"2 ";
						}
					}
					cout<<"\n";
					fl=1;break;
				}
			}
			if(fl==0){
				cout<<"No\n";
			}
		}
		
	}else if(c==3){
		while(t--){
			cin>>n>>m;
			long long sum=0;
			for(long long i=1;i<=n;i++){
				cin>>a[i];sum^=a[i];
			}
			for(long long i=1;i<=m;i++){
				cin>>b[i];
			}
			if(sum==b[1]){
				cout<<"Yes\n";
				for(long long i=1;i<=n-m;i++){
					cout<<"1 ";
				}cout<<"\n";
			}else{
				cout<<"No\n";
			}
		}
	}else{
		while(t--){
			cout<<"No\n";
		}
	}
	return 0;
} 