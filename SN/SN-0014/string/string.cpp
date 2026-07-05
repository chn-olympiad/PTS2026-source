#include<bits/stdc++.h>
using namespace std;
int id,t,n,m,a[303],now[303];
string b[303],c[303];
void q1(){
	if(n==1){
		cout<<"Impossible"<<endl;
	}
	
}
void sol(){
	cin>>n>>m;
	int s=0;
	for(int i=1;i<=n;i++){
		char x;
		cin>>x;
		a[i]=x-'0';
		s+=a[i];
	}
	for(int i=n;i<=15;i++){
		for(int j=0;j<(1<<i);j++){
			for(int k=0;k<i;k++){
				if(((j>>k)&1)==1){
					now[k+1]=1;
				}
				else{
					now[k+1]=0;
				}
			}
			int u=0,v=0;
			for(int k=1;k<=i-n+1;k++){
				for(int h=k;h<=k+n-1;h++){
					if(now[h]==a[h-k+1]){
						u++;
					}
				}
				if(u!=n){
					u=0;
				}
				else{
					break;
				}
			}
			if(u==0){
				continue;
			}
			for(int k=1;k<=i;k++){
				for(int h=k;h<=i;h++){
					if(h-k+1>n){
						break;
					}
					if(now[h]==a[h-k+1]){
						if(h-k+1!=n){
							v++;
						}
					}
					else if(now[h]>a[h-k+1]){
						break;
					}
					else{
						v+=i-h+1;
						break;
					}
				}
			}
			if(v==m){
				for(int k=1;k<=i;k++){
					cout<<now[k];
				}
				cout<<endl;
				return;
			}
		}
	}
	cout<<"Impossible"<<endl;	
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>id>>t;
	cout<<t<<endl;
	for(int i=1;i<=t;i++){
		sol();
	}
}
