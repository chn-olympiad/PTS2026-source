#include <bits/stdc++.h>
#define ll long long
using namespace std;
const ll N=2010;
ll c,n,m,s,t,o1,o2,r,pr[N],ans[N][N],cnt;
struct node1{
	ll len,id;
}son[N];
struct node2{
	ll from,to,nxt;
}a[2*N];
void add(ll u, ll v, ll i) {
	a[i].from=u;
	a[i].to=v;
	a[i].nxt=pr[u];
	pr[u]=i;
}
void dfs(ll x, ll fa) {
	for(ll i=pr[x]; i; i=a[i].nxt) {
        if(a[i].to==fa) continue;
        dfs(a[i].to,x);
        son[x].len+=son[a[i].to].len*2;
	}
    return ;
}
bool cmp(node1 x, node1 y) {
	return x.len>y.len;
}
int main() {
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie();
	cout.tie();
    cin>>c>>n;
    for(ll i=1; i<n; i++) {
    	ll u,v;
    	cin>>u>>v;
    	add(u,v,++cnt);
    	add(v,u,++cnt);
	}
	for(ll i=1; i<=n; i++) {
		for(ll j=1; j<=n; j++) son[j].id=j,son[j].len=1;
		dfs(i,0);
		sort(son+1,son+n+1,cmp);
		ll o=0;
		for(ll j=1; j<=n; j++) {
			if(son[j].len!=son[j-1].len) {
				ans[i][son[j].id]=++o;
			}else {
				ans[i][son[j].id]=o;
			}
		}
	}
	cin>>m;
	while(m--) {
		cin>>s>>t>>o1>>o2>>r;
		if(ans[s][t]<=r) cout<<1<<endl;
		else cout<<0<<endl;
	}
	return 0;
}