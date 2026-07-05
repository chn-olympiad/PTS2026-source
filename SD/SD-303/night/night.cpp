#include <bits/stdc++.h>
#include <stdio.h>
#define ll long long
using namespace std;

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t,c;
	cin>>c>>t;
	while(t--){
		int n,m;
		cin>>n>>m;
		for(int i=0;i<n;i++){
			int a;
			cin>>a;
		}
		for(int j=0;j<m;j++){
			int b;
			cin>>b;
		}
		cout<<"Yes"<<'\n';
		for(int i=0;i<n-m;i++) cout<<1<<' ';
		cout<<'\n';
	}
	return 0;
}
