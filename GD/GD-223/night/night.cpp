#include<bits/stdc++.h>
using namespace std;
const int N=5005;
int c,tt,a[N],b[N],n,m,q[20],op[3*N];

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>tt;
	if(c<=2){
		for(int sd=1;sd<=tt;sd++){
			cin>>n>>m;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int i=1;i<=m;i++)cin>>b[i];
			int fg=0;
			if(n==m){
				int flag=1;
				for(int p=1;p<=n;p++){
					if(a[p]!=b[p]){
						flag=0;
						break;
					}
				}
				if(flag)cout<<"Yes"<<endl;
				continue;
			}
			for(int i=0;i<(1<<(n-m));i++){
				long long l=n+1,r=2*n;
				for(int j=1;j<=n;j++){
					op[n+j]=a[j];
				}
				for(int j=1;j<=n-m;j++){
					if(((i>>(j-1))&1)){
						op[r+1]=op[l]^op[l+1];
						l+=2;
						r+=1;
					}
					else{
						op[l-1]=op[r]^op[r-1];
						l-=1;
						r-=2;
					}
					
					
				}int flag=1,s1=2^4;
				for(int p=l;p<=r;p++){
					if(b[p-l+1]!=op[p]){
						flag=0;
						break;
					}
				}
				if(flag==1){
				cout<<"Yes"<<endl;
					for(int j=1;j<=n-m;j++){
						if(((i>>(j-1))&1)){
							cout<<"1 ";
						}
						else{
							cout<<"2 ";
						}
					}
					cout<<endl;
					fg=1;
					break;
				}
			} 
			if(fg==0){
				cout<<"No"<<endl;
			}			
		}
	}
	else if(c==3){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		long long hj=a[1];
		for(int i=2;i<=n;i++){
			hj=hj^a[i];
		}
		if(hj==b[1]){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			cout<<endl; 
		}
		else{
			cout<<"No"<<endl;
		}
	}
	return 0;
}
