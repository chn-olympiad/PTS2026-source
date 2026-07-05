#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5005,mod=998244353;
int idx,T;
int n;
vector<int> e[N];
struct node{
	int p,q;//p/q
	node operator + (const node&A)const{
		node temp;
		temp.q=q*A.q;
		temp.p=p*A.q+A.p*q;
		int d=__gcd(temp.p,temp.q);
		temp.p/=d;
		temp.q/=d;
		return temp;
	}
	node operator - (const node&A)const{
		node temp;
		temp.q=q*A.q;
		temp.p=p*A.q-A.p*q;
		int d=__gcd(temp.p,temp.q);
		temp.p/=d;
		temp.q/=d;
		return temp;
	}
	node operator / (const node&A)const{
		node temp;
		temp.p=p*A.q;
		temp.q=q*A.p;
		int d=__gcd(temp.p,temp.q);
		temp.p/=d;
		temp.q/=d;
		return temp;
	}
	node operator * (const node&A)const{
		node temp;
		temp.p=p*A.p;
		temp.q=q*A.q;
		int d=__gcd(temp.p,temp.q);
		temp.p/=d;
		temp.q/=d;
		return temp;
	}
}a[N][N],l[N];
vector<node> vec;
node ans;
void clear(){
	for(int i=1;i<=n;i++){
		e[i].clear();
		l[i]=(node){0,1};
	}
	vec.clear();
	ans=(node){0,1};
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			a[i][j]=(node){0,1};
}
void dfs(int u,int fa){
	//cout<<u<<" "<<fa<<"\n";
	node sum={0,1};
	for(int v : e[u]){
		if(v==fa) continue;
		dfs(v,u);
		sum=sum+l[v];
	}
	for(int v : e[u]){
		if(v==fa) continue;
		a[u][v]=l[v]/sum;
		l[u]=l[u]+((l[v]+(node){1,1})*a[u][v]);
	}
	if(l[u].p==0){
		l[u]=(node){1,1};
	}
}
void dfs1(int dep,int cnt,node gl){
	if(dep==vec.size()){
		ans=ans+gl*(node){cnt,1};
		return;
	}
	dfs1(dep+1,cnt+1,gl*((node){1,1}-vec[dep]));
	dfs1(dep+1,cnt,gl*vec[dep]);
}
void calc(){
	 // for(auto x : vec)
	 // 	cout<<x.p<<" "<<x.q<<"\n";
	dfs1(0,0,(node){1,1});
}
void solve(int u,int fa){
	for(int v : e[u]){
		if(v==fa) continue;
		vec.push_back(a[u][v]);
		//cout<<"v="<<v<<" :\n";
		calc();
		//cout<<"ans="<<ans.p<<"/"<<ans.q<<"\n";
		solve(v,u);
		vec.pop_back();
	}
}
int qpow(int x,int y){
	int res=1;
	while(y){
		if(y&1) res=(res*x)%mod;
		x=(x*x)%mod;
		y>>=1;
	}
	return res;
}
void sub1(){
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		cout<<0<<"\n";
		for(int i=1;i<=n;i++)
			e[i].clear();
	}
}
void sub2(){
	while(T--){
		cin>>n;
		clear();
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1,0);
		// cout<<"ok\n";
		// for(int i=1;i<=n;i++)
		// 	cout<<l[i].p<<"/"<<l[i].q<<"\n";
		// for(int i=1;i<=n;i++){
		// 	for(int j=1;j<=n;j++)
		// 		cout<<a[i][j].p<<"/"<<a[i][j].q<<" ";
		// 	cout<<"\n";
		// }
		//return 0;
		solve(1,0);
		//cout<<ans.p<<"/"<<ans.q<<"\n";
		cout<<ans.p*qpow(ans.q,mod-2)%mod<<"\n";
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>idx>>T;
	if(idx==6 || idx==7){
		sub1();
	}
	else{
		sub2();
	}
	return 0;
}