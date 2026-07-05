#include<bits/stdc++.h>
using namespace std;
int u[100005],v[100005];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	int n;
	cin>>n;
	for(int i=1;i<n;i++) cin>>u[i]>>v[i];
	int T;
	cin>>T;
	while(T--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<(s+t)%2<<"\n";
	}
	return 0;
}
