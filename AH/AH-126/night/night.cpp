#include<iostream>
using namespace std;
int a[1010],b[1010];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t>0){
		t--;
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(n==m){
			int f=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					f=0;
					break;
				}
			}
			if(f==1){
				cout<<"Yes"<<endl;
				cout<<endl;
			}
		}
		cout<<"No"<<endl;
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
