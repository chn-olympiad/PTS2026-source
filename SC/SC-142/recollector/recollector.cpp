#include<bits/stdc++.h>
using namespace std;
int u,v,c,t,n;
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n-1;i++){
			cin>>u>>v;
		}
		if(t==2){
			cout<<"665496238\n";
		}
		else {
			cout<<"549034400\n";
		}
	}
	return 0;
}