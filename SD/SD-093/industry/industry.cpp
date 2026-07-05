#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define pb(x) push_back(x)
using namespace std;
mt19937_64 rd(time(0));
const ll N=1e5+5,M=3005;
ll n,zong[N],f[N],ans[M][M],m,c,dep[N],bei[N][24],Ans[N];
vector<ll> e[N],wen[N],wenid[N];
struct node{
	ll x,val;
}a[N];
bool cmp(node x,node y){
	return x.val>y.val;
}
void dfs(ll x,ll fa){
	ll sum=0;zong[x]=f[x]=0;
	for(int v:e[x]){
		if(v==fa)continue;
		dfs(v,x);sum++;
		zong[x]+=zong[v];f[x]+=zong[v];
	}
	zong[x]+=f[x];
	a[x].x=x,a[x].val=f[x];
	if(!sum)zong[x]=1,f[x]=0;
}
void solve(){
	for(int i=1;i<=n;i++){
		dfs(i,0);
		sort(a+1,a+n+1,cmp);
		ll sum=0,l=1;
		for(int j=1;j<=n;j++){
			while(j!=1&&a[l].val>a[j].val)sum++,l++;
			ans[i][a[j].x]=sum+1;
		}
	}
	while(m--){
		ll s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(ans[s][t]<=r)cout<<1;
		else cout<<0;cout<<endl;
	}
}
void dfs2(ll x,ll fa){
	dep[x]=dep[fa]+1;
	for(int v:e[x]){
		if(v==fa)continue;
		bei[v][0]=x;
		dfs2(v,x);
	}
}
ll lca(ll u,ll v){
	if(dep[u]<dep[v])swap(u,v);
	for(int i=20;i>=0;i--)if(dep[bei[u][i]]>=dep[v])u=bei[u][i];
	if(u==v)return u;
	for(int i=20;i>=0;i--)
		if(bei[u][i]!=bei[v][i])u=bei[u][i],v=bei[v][i];
	return bei[u][0];
}
void solve3(){
	dfs2(1,0);
	for(int i=1;i<=20;i++)
		for(int j=1;j<=n;j++)
			bei[j][i]=bei[bei[j][i-1]][i-1];
	while(m--){
		ll s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(!ox&&!oy){
			if(s==t)cout<<1;
			else cout<<0;
		}
		else if(!ox&&oy){cout<<1;}
		else if(ox&&!oy)cout<<1;
		else{
			ll lc=lca(s,t);
			cout<<dep[s]+dep[t]-2*dep[lc]+1;
		}
		cout<<endl;
	}
}
void solve2(){
	ll y=0;
	for(int i=1;i<=n;i++)if(e[i].size()>e[y].size())y=i;
	while(m--){
		ll s,t,ox,oy,r,p=0;
		cin>>s>>t>>ox>>oy>>r;
		if(!ox&&!oy){
			if(s==y){
				if(t==y)p=1;
				else p=2;
			}
			else{
				if(t==s)p=1;
				else if(t==y)p=2;
				else p=3;
			}
			if(p<=r)cout<<1;
			else cout<<0;
		}
		else if(!ox&&oy){
			if(s==y){
				if(t==s)cout<<1;
				else {
					if(r>=2)cout<<2;
					else cout<<1;
				}
			}
			else{
				if(t==y){
					if(r>=2)cout<<2;
					else cout<<1;
				}
				else {
					if(r>=3)cout<<3;
					else if(r>=2)cout<<2;
					else cout<<1;
				}
			}
		}
		else if(ox&&!oy){
			if(s==t)cout<<1;
			else if(s==y){
				if(r>=2)cout<<2;
				else cout<<1;
			}
			else{
				if(t==y){
					
				}
				else{
					
				}
			}
		}
		else{
			
		}
	}
}
void huan(ll x,ll fa){
	ll ass=0;
	for(int v:e[x])
		if(f[v]>ass)ass=f[v];
	for(int i=0;i<wen[x].size();i++){
		ll v=wen[x][i];
		if(f[v]==ass)Ans[wenid[x][i]]++;
	}
	for(int v:e[x]){
		if(v==fa)continue;
		ll yuan=f[x],yuan2=zong[x];
		ll yuan3=f[v],yuan4=zong[v];
		zong[x]-=f[x];zong[x]-=zong[v];f[x]-=zong[v];zong[x]+=f[x];
		if(e[x].size()==1)f[x]=0,zong[x]=1;
		zong[v]-=f[v];if(e[v].size()==1)zong[v]=0;
		f[v]+=zong[x];zong[v]+=zong[x]+f[v];
		huan(v,x);
		f[x]=yuan,zong[x]=yuan2;f[v]=yuan3,zong[v]=yuan4;
	}
}
void solve4(){
	for(int i=1;i<=m;i++){
		ll s,t,ox,oy,r;
		cin>>s>>t;cin>>ox>>oy>>r;
		if(s==t)Ans[i]=1;
		wen[s].pb(t);wenid[s].pb(i);
	}
	dfs(1,0);huan(1,0);
	for(int i=1;i<=m;i++){
		cout<<Ans[i]<<endl;
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		ll u,v;cin>>u>>v;
		e[u].pb(v);e[v].pb(u);
	}
	cin>>m;
	if(c>=5&&c<=8){
		solve();return 0;
	}
	if(c==1){
		solve2();return 0;
	}
	if(c==2){
		solve3();return 0;
	}
	if(c==3||c==4){
		solve4();return 0;
	}
	return 0;
}/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/
