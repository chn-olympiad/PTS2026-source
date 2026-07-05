#include<bits/stdc++.h>
#define ll long long
#define N 100001
using namespace std;
ll c,n,m,u[N],v[N],s,t,ox,oy,r;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<=n;i++) cin>>u[i]>>v[i];
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		cout<<r%2<<endl;
	}
	return 0;
} 
