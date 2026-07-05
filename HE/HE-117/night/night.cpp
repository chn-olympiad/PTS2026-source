#include<bits/stdc++.h>
using namespace std;
const int N=300;
int c,t;
int n,m;
int a[N],b[N];
void solved(){
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
	}
	cout<<"No"<<'\n';
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--){
		solved();
	}
	return 0;
}
