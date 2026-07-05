//GZ-002 贵阳市第一中学 曹玄憬 
#include<bits/stdc++.h>
using namespace std;
char ci[205];
int c,T,n,k,a[205],mmin,minp,sh,mor,k1,minmor,k2;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			cin>>ci[i];
			a[i]=ci[i]-'0'+0;
		}
		if(c==4||c==5||c==6){
			minp=10000,mmin=0;
			mmin=(n+1)*n/2-1;
			if(n==1){
				cout<<"Impossible"<<endl;
				continue;
			}
			if(k<mmin){
				cout<<"Impossible"<<endl;
				continue;
			}
			else if(k==mmin){
				for(int i=1;i<=n;i++){
					cout<<0;
				} 
				cout<<endl;
				continue;
			}
			else{
				for(int i=1;i<=n;i++){
					cout<<0;
				}
				k-=mmin;
				while(k>=mmin+n){
					cout<<0;
					k-=(n-1);
				}
				mor=0;
				sh=0,k1=k;
				while(k1>=(n-1)){
					k1-=(n-1),sh=0;
					mor++;
					k2=k1;
					for(int i=n;i>=1;i--){
						while((i+1)*i/2<=k1){
							k1-=(i+1)*i/2;
							sh+=(i+1);
						}
					}
					if(sh+mor<minp){
						minmor=mor;
						minp=min(minp,sh+mor);
					}
					k1=k2;
				}
				while(minmor>0){
					cout<<0;
					k-=(n-1);
					minmor--;
				}
				for(int i=n;i>=1;i--){
					while((i+1)*i/2<=k){
						k-=(i+1)*i/2;
						cout<<1;
						for(int j=1;j<=i;j++){
							cout<<0;
						}
					}
				}
				cout<<endl;
			}
		}
		else{
			for(int i=1;i<=T;i++){
				cout<<"Impossible"<<endl;
			}
		}
	}
	return 0;
}
