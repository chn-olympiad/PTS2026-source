#include<bits/stdc++.h>
using namespace std;
int C,T,n,m,a[10000],b[10000];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		int n1=0,n2=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			n1^=a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
			n2^=b[i];
		}
		if(n1==n2){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++){
				cout<<1<<" ";
			}
			cout<<endl;
		}else{
			cout<<"No"<<endl;
		}
	}
	return 0;
}
