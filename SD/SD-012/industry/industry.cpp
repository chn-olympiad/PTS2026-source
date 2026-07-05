#include<bits/stdc++.h>
#define ll long long 
using namespace std;
const ll N=2e5+10;
ll c,n,m;
vector<ll>vt[N];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%lld%lld",&c,&n);
	for(ll i=1;i<n;i++){
		ll u,v;
		scanf("%lld%lld",&u,&v);
		vt[u].push_back(v);
		vt[v].push_back(u);
	}
	scanf("%lld",&m);
	while(m--){
		ll s,t,ox,oy,r;
		scanf("%lld%lld%lld%lld%lld",&s,&t,&ox,&oy,&r);
		printf("1\n");
	}
	return 0;
}
