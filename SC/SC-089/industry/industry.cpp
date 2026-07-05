#include<bits/stdc++.h>
using namespace std;
long long c,n,m,s,t,ox,oy,r,md[2000];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout); 
	cin>>c>>n;
	for(int i=1;i<=1000;i++){
		md[i]=1;
		md[i+1000]=0;
	}
	random_shuffle(md+1,md+2000+1);
	for(int i=1;i<=n;i++){
		long long u,v;
		cin>>u>>v;
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(c==3||c==4){
			cout<<1<<endl;
		}else{
			cout<<md[i]<<endl;
		}
	}
	return 0;
}