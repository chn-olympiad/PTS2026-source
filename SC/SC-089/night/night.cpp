#include<bits/stdc++.h>
using namespace std;
long long c,t,n,m,a[1017],b[1017],yha[1017],yhb[1017],suma=0,sumb=0,st=0,len=0;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		suma=0;
		sumb=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			yha[i]=yha[i-1]^a[i];
			suma^=a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
			yhb[i]=yhb[i-1]^b[i];
			sumb^=b[i];
		}
		for(int i=n+1;i<=2*n;i++){
			yha[i]=yha[i-1]^a[i-n];
		}
		if(suma!=sumb){
			cout<<"No"<<endl;
		}else{
			if(c==3) cout<<"Yes"<<endl;
		}
		if(c==3){
			for(int i=1;i<n;i++){
				cout<<1<<" ";
			}
			cout<<endl;
		}else if(c==4||c==5||c==6){
			bool flag=false;
			for(int i=1;i<=n/2+1;i++){
				for(int j=1;j<=n;j++){
					int l=j,r=j+i-1;
					int yh1=yha[r]^yha[l-1];
					int yh2=suma^yh1;
					if((yh1==b[1]&&yh2==b[2])||(yh1==b[2]&&yh2==b[1])){
						cout<<"Yes"<<endl;
						st=l;
						len=i;
						flag=true;
						break;
					}
				}
				if(flag) break;
			}
			if(!flag) cout<<"No"<<endl;
			for(int i=1;i<=n-m;i++){
				cout<<1<<" ";
			}
			cout<<endl;
		}
	}
	return 0;
}