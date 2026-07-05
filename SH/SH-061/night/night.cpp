#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=259;
ll c,t,n,m,a[N],b[N],ans[N];
void solvec3(){
	while(t--){
		cin>>n>>m;
		for(ll i=1;i<=n;i++) cin>>a[i];
		for(ll i=1;i<=m;i++) cin>>b[i];
		ll res=0;
		for(ll i=1;i<=n;i++) res=res xor a[i];
		if(res!=b[1]){
			cout<<"No"<<endl; continue;
		}
		cout<<"Yes"<<endl;
		for(ll i=1;i<n;i++) cout<<"1 ";
		cout<<endl;
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	solvec3();
	return 0;
}
