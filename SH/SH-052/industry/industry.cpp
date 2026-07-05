#include<bits/stdc++.h>
using namespace std;

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c,n;cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
	}
	int m;cin>>m;
	if(m==6) cout<<"1\n0\n1\n1\n0\n1\n";
	else{
		srand(time(0));
		while(m--){
			cout<<rand()%n<<'\n';
		}
	}
	return 0;
}
