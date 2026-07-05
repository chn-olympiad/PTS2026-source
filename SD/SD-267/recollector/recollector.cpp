#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define up(_i,_l,_r) for(auto _i=_l;_i<=_r;_i++)
using namespace std;
const int mod=998244353;
ll Pow(ll a,ll b){
	ll ans=1;
	while(b){
		if(b&1) ans=ans*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return ans;
}
ll inv(ll x){return Pow(x,mod-2);} 
struct node{
	ll a,b;//a/b
	node yf(){
		int g=__gcd(a,b);
		return (node){a/g,b/g};
	}
	friend node operator+ (node x,node y){
		return (node){x.a*y.b+y.a*x.b,x.b*y.b}.yf();
	}
	friend node operator- (node x,node y){
		return (node){x.a*y.b-x.b*y.a,x.b*y.b}.yf();
	}
	friend node operator* (node x,node y){
		return (node){x.a*y.a,x.b*y.b}.yf();
	}
	friend node operator/ (node x,node y){
		node nw={y.b,y.a};
		return x*nw;
	}
	friend node operator* (int a,node x){
		return (node){a*x.a,x.b}.yf();
	}
};
void put(node x){cout<<x.a<<' '<<x.b<<endl;}
int c,T,n;
const int N=5005;
vector<int> G[N];
node p[N],len[N],ans[N];
bool leaf[N];
void dfs(int x,int from){
	if(leaf[x]){
		len[x]={1,1};
		return;
	}
	node sum={0,1};
	for(auto to:G[x]){
		if(to==from) continue;
		dfs(to,x);
		sum=sum+len[to];
	}
	for(auto to:G[x]){
		p[to]=len[to]/sum;
		len[x]=len[x]+(len[to]+(node){1,1})*p[to];
	}
}
void getans(int x,int from){
	ans[x]=ans[from]*p[x]+(ans[from]+(node){1,1})*((node){1,1}-p[x]);
	for(auto to:G[x]){
		if(to==from) continue;
		getans(to,x);
	}
}
void solve(){
	up(i,1,n) G[i].clear();
	memset(leaf,0,sizeof(leaf));
	cin>>n;
	bool tag=1;
	up(i,1,n-1){
		int u,v;cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
		if(v-u!=1) tag=0;
	}
	if(tag){
		cout<<0<<endl;
		return;
	}
	up(i,2,n){
		if(G[i].size()==1) leaf[i]=1;
	}
	up(i,1,n) len[i]={0,1};
	dfs(1,0);p[1]={1,1};
	ans[0]={0,1};
	getans(1,0);
//	up(i,1,n){
//		cout<<i<<' ';put(ans[i]);
//	}
	node sum={0,1};
	up(i,1,n){
		sum=sum+ans[i];
	}
	cout<<sum.a*inv(sum.b)%mod<<endl;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

117/20
*/
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		solve();
//		cout<<"DEBUG"<<endl;
	}
	return 0;
}

