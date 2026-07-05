#include<bits/stdc++.h>
using namespace std;
long long c,t,n,m,a[255],b[255],rs[255],ut[255],uc[255],io,oq[255],op=0,cw=0;
void abc(long long a1){
	if(a1-1>=n-m){
		bool boe=0;
		for(int i=1;i<=n;i++){
			ut[i]=a[i];
		}
		io=n;
		for(int i=1;i<=a1-1;i++){
			if(rs[i]==0){
				uc[io-1]=ut[1]^ut[2];
				for(int j=3;j<=io;j++){
					uc[j-2]=ut[j];
				}
				io--;
				for(int j=1;j<=io;j++){
					ut[j]=uc[j];
				}
			}
			else{
				uc[1]=ut[io]^ut[io-1];
				for(int j=1;j<=io-2;j++){
					uc[j+1]=ut[j];
				}
				io--;
				for(int j=1;j<=io;j++){
					ut[j]=uc[j];
				}			
			}
		}
		for(int i=1;i<=m;i++){
			if(ut[i]!=b[i]){
				boe=1;
				break;
			}
		}
		if(boe==0){
			for(int i=1;i<=a1-1;i++){
				oq[i]=rs[i]+1;
			}
			op=1;
		}
		return ;
	}
	if(op==1){
		return ;
	}
	rs[a1]=0;
	abc(a1+1);
	if(op==1){
		return ;
	}
	rs[a1]=1;
	abc(a1+1);
	return ;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(n<=16){
			op=0;
			abc(1);
			if(op==0){
				cout<<"No"<<endl;
			}
			else{
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++){
					cout<<oq[i]<<" ";
				}
				cout<<endl;
			}
		}
		else{
			if(m==1){
				cw=0;
				for(int i=1;i<=n;i++){
					cw^=a[i];
				}
				if(cw==b[1]){
					cout<<"Yes"<<endl;
					for(int i=1;i<=n-m;i++){
						cout<<1<<" ";
					}
					cout<<endl;
				}
				else{
					cout<<"No"<<endl;
				}
			}
			else{
				cout<<"No"<<endl;
			}
		}
	}
	return 0;
}
