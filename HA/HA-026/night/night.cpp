#include<bits/stdc++.h>
using namespace std;
const int N=300;
int C,T;
int n,m;
int a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i]; 
		//if(m==1){
			for(int i=1;i<=n;i++){
				b[m]^=a[i];
			}
			if(b[m]==0){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)cout<<1<<" ";
				cout<<endl;
			}
			else{
				cout<<"No"<<endl;
			}
		//}
	}
	return 0;
}
