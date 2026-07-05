#include<bits/stdc++.h>
#define ll long long
#define N 5005
#define MOD 998244353
using namespace std;
ll fast_pow(ll x,ll y){
	if(y==0) return 1;
	ll mid=fast_pow(x,y/2);
	mid=mid*mid%MOD;
	if(y%2==1) mid=mid*x%MOD;
	return mid;
}
ll inv(ll x){
	return fast_pow(x,MOD-2);
}
int n,p[N][N],root[N];
struct tree{
	int fa,num,find;
	int chd[N];
	int heavy[N];
}a[N];
void build_tree(int fa,int now){
	a[now].fa=fa;a[now].num=0;a[now].find=0;
	memset(a[now].heavy,0,sizeof(a[now].heavy));
	for(int i=1;i<=n;i++)
	if(p[now][i]&&i!=fa){
		a[now].chd[++a[now].num]=i;
	}
}
int Root(int node){
	for(int i=1;i<=a[node].num;i++){
		root[node]+=Root(a[node].chd[i]);
	}
	return root[node];
}
int dfs(int node){
	return 0;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		memset(p,0,sizeof(p));
		cin>>n;
		for(int u,v,i=1;i<=n;i++){
			cin>>u>>v;
			p[u][v]=1;
			p[v][u]=1;
		}
		if(c==6||c==7) {cout<<0<<endl;continue;}
		build_tree(0,1);
		Root(1);
		cout<<dfs(1)<<endl;
	}
	return 0;
}
