#include<bits/stdc++.h> //4pts
using namespace std;
int a[999],b[999];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		int n,m;
		cin>>n>>m;
		int chk=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			chk^=a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
			chk^=b[i];
		}
		if(chk!=0){
			cout<<"No"<<'\n';
		}
		else{
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++){
				cout<<1<<' ';
			}
			cout<<'\n';
		}
	}
}
