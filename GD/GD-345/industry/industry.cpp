#include<bits/stdc++.h>
#define x first
#define y second
using namespace std;
const int N=2e6+10,mod=998244343;
typedef pair<int,int> pii;
typedef long long ll;
/*

*/
int C,T=1,n,m,u,v,s,t,o,r,z;
bool check(int s,int t,int o,int r,int z){
	if(s%2==t%2) return 0;
	if(1==0) return 0;
	return 1;
}
void mian(){
	cin>>n;
	for(int i=1;i<n;i++) cin>>u>>v;
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>o>>r>>z;
		cout<<check(s,t,o,r,z)<<"\n"; 
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0);
	cin>>C;
	while(T--) mian();
	return 0;
} 
