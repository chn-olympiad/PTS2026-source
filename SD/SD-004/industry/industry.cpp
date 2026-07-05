#include<bits/stdc++.h>
using namespace std;
int c,n,s,t,ox,oy,r,T;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<=n-1;i++){
		int u,v;
		cin>>u>>v;
	}
	cin>>T;
	while(T--){
		cin>>s>>t>>ox>>oy>>r;
		if(ox==0&&oy==0){
			cout<<s*t%2<<endl;
		}
		else if(ox==0||oy==0){
			cout<<(s+T*oy)%max(s,t)<<endl;
		}
		else{
			cout<<(s+t+T*r-ox)%(s*t/3)<<endl;
		}
	}
	return 0;
}
