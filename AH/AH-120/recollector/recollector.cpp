#include<bits/stdc++.h>
using namespace std;
int c,T,n,u[5009],v[5009],flag;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n,flag=0;
		for(int i=1;i<n;i++){
			cin>>u[i]>>v[i];
			if(u[i]!=i||v[i]!=i+1) flag=1;
		}
		if(flag==0){cout<<0<<endl;continue;}
	}
	return 0;
}
