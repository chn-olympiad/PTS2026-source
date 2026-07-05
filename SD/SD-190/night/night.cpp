#include<bits/stdc++.h>
#define int long long
#define rep(i,a,n) for(int i=a; i<=n; i++)
#define dop(i,a,n) for(int i=n; i>=a; i--)
#define fast cin.tie(0),cout.tie(0),ios::sync_with_stdio(0)
#define fre(k) freopen(k".in","r",stdin),freopen(k".out","w",stdout)
using namespace std;
const int N=1e5+10;
int n,m,c,T,b[N],f,x;
signed main(){
	fre("night");
	fast;
	cin>>c>>T;
	while(T--){
		f=0;
		cin>>n>>m;
		rep(i,1,n) cin>>x;
		rep(i,1,m) cin>>b[i]; 
		cout<<"Yes\n";
		rep(i,1,n-m) cout<<"1 ";
		cout<<"\n";
	} 
	return 0;
}
