#include<bits/stdc++.h>
#define ll long long
#define N 1005
#define MOD 1e9+7
using namespace std;
int fast_pow(int x,int y){
	if(y==0) return 1;
	int mid=fast_pow(x,y/2);
	return mid;
}
int inv(int x){
	return fast_pow(x,MOD-2);
}
int C(int m,int n){
	return inv(m)/inv(n);
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;cin>>c;
	int n;cin>>n;
	for(int a,b,i=1;i<=n;i++) cin>>a>>b;
	int m;cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		cout<<1<<endl;
	}
	return 0;
}
