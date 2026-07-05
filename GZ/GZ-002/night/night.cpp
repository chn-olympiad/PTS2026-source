//GZ-002 贵阳市第一中学 曹玄憬 
#include<bits/stdc++.h>
using namespace std;
int c,T,n,m,a[100],b[100],q3,tr,f1a=1000,f1b=1000;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout); 
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		q3=0,tr=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			q3=q3^a[i];
			if(a[i]==1&&i<f1a){
				f1a=i;
			}
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
			tr=tr^b[i];
			if(b[i]==1&&i<f1b){
				f1b=i;
			}
		}
		if(tr!=q3){
			cout<<"No"<<endl;
			continue;
		}
		if(c==3){
			if(q3==tr){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-1;i++){
					cout<<1<<" ";
				}
				cout<<endl;
			}
			else{
				cout<<"No"<<endl;
			}
			continue;
		}
		if(c>=12&&c<=16){
			if(m==n){
				if(f1a==f1b){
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
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++){
					cout<<1<<" ";
				} 
				cout<<endl;
			}
			continue;
		}
		if(c==4||c==5||c==6){
			if(q3==tr){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++){
					cout<<1<<" ";
				} 
				cout<<endl;
			}
			else{
				cout<<"No"<<endl;
			}
			continue;
		}
		cout<<"No"<<endl;
	}
	return 0;
}
