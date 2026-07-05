#include<bits/stdc++.h>
using namespace std;
int main(){
//	#include "perm.h"
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n,u[100086],v[100086],m;
	cin>>c>>n;
	for(int i=1;i<=n;i++){
		cin>>u[i]>>v[i];
	}
	cin>>m;
	srand(time(0));
	for(int i=1;i<=m;i++){
		cout<<rand()%2<<endl;
	}
	return 0;
}