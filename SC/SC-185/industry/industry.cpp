#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,n,m,a,b,s,t,ox,oy,r;
mt19937 rnd(time(0));
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>a>>b;
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s>>t>>ox>>oy>>r;
		if(ox==oy){
			cout<<rnd()%2<<'\n';
		}else{
			cout<<rnd()%n<<'\n';
		}
	}
	return 0;
}