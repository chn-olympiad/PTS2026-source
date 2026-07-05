#include<bits/stdc++.h>
using namespace std;
#define N 1000010
#define ll long long
ll c,t,n,m,p,q;
ll a[N],b[N];
void solve(){
	q=p=0;
	cin>>n>>m;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		while(a[i]>pow(2,p)) p++;
	}
	for(int i=1;i<=m;i++){
		cin>>b[i];
		while(b[i]>pow(2,q)) q++;
	}
	if(q>p) cout<<"No"<<endl;
	else cout<<"Yes"<<endl;
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
