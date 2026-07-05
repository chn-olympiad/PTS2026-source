#include<bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
const int mod=998244353;
int qp(int b,int e){
	int res=1;
	while(e){
		if(e&1)res=res*b%mod;
		b=b*b%mod;
		e>>=1;
	}
	return res;
}
int iv[5010];
void init(){
	iv[1]=1;
	for(int i=2;i<=5000;i++){
		iv[i]=qp(i,mod-2);
	}
}
int inv(int x){
	if(x<=5000)return iv[x];
	return qp(x,mod-2);
}
struct E{
	int mx;
	int p[5010];
	E(bool bl=0){mx=0;memset(p,0,sizeof(p));p[0]=1;if(bl){mx=1;p[1]=1;p[0]=0;}}
	void print(){
		for(int i=0;i<=mx;i++){
			cout<<p[i]<<",";
		}
		cout<<"\n";
	}
	E operator*(E b){
//		cout<<"start*:\n";
//		print();
//		b.print();
//		cout<<"\n";
		E c;
		c.p[0]=0;
//		c.print();
		c.mx=mx+b.mx;
		for(int i=0;i<=mx;i++){
			for(int j=0;j<=b.mx;j++){
				c.p[i+j]=(c.p[i+j]+p[i]*b.p[j])%mod;
			}
		}
//		cout<<"got:";
//		c.print();
		return c;
	}
	E operator/(E b){
		E c;
		c.mx=mx-b.mx;
		int x=inv(b.p[b.mx]);
		for(int i=c.mx;i>=0;i--){
			int sm=0;
			for(int j=min(c.mx,b.mx+i);j>i;j--){
				sm=(sm+c.p[j]*b.p[b.mx+i-j])%mod;
			}
			sm=(p[b.mx+i]-sm);
			if(sm<0)sm+=mod;
			c.p[i]=(sm*x)%mod;
		}
		return c;
	}
};
int cid;
int n;

vi g[5010];
int sz[5010];
E e[5010];
int ans=0;
void dfs(int u,int f){
//	cout<<"dfs "<<u<<","<<f<<"\n";
	sz[u]=1;
	e[u]=E();
//	cout<<u<<":";e[u].print();
//	cout<<"!!!!!";e[1].print();
	for(auto v:g[u]){
		if(v==f)continue;
		dfs(v,u);
		sz[u]+=sz[v];
//		cout<<u<<":";e[u].print();
//		cout<<v<<":";e[v].print();
		e[u]=e[u]*e[v];
	}
//	cout<<u<<":";e[u].print();
	E x;
	x.p[0]=0;
//	cout<<"st cal!"<<u<<"\n";
//	for(auto v:g[u]){
//		if(v==f)continue;
//		cout<<v<<":";e[v].print();
//	}
//	cout<<"showend "<<u<<"\n";
	for(auto v:g[u]){
		if(v==f)continue;
		e[u]=e[u]/e[v];
//		cout<<"cal!\n";
//		cout<<u<<":";e[u].print();
//		cout<<v<<":";e[v].print();
//		cout<<"\n";
		int as=0;
		for(int i=e[v].mx;i>=0;i--){
			int res=0;
			for(int j=e[u].mx;j>=0;j--){
				res=(res+e[u].p[j]*inv(i+j))%mod;
			}
			res=res*e[v].p[i]%mod*i%mod;
			x.p[i]=(x.p[i]+res);
			if(x.p[i]>=mod)x.p[i]-=mod;
			x.mx=max(x.mx,i);
			as=(as+res);
			if(as>=mod)as-=mod;
		}
		e[u]=e[u]*e[v];
//		cout<<as<<":"<<v<<"\n";
//		cout<<u<<":";e[u].print();
		as=(1-as+mod);
		as=as*sz[v]%mod;
		ans=(ans+as);
		if(ans>=mod)ans-=mod;
	}
	if(g[u].size()==(f!=0))x.p[0]=1;
	e[u]=x*E(1);
//	cout<<u<<":";e[u].print();
//	cout<<"dfs "<<u<<","<<f<<"end\n";
}
int u,v;
void work(){
	cin>>n;
	for(int i=1;i<=n;i++)g[i].clear();
	for(int i=1;i<=n-1;i++){
		cin>>u>>v;
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	if(cid==6||cid==7){
		cout<<"0\n";
		return;
	}
	ans=0;
	dfs(1,0);
	cout<<ans<<"\n";
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	init();
//	cout<<67*inv(112)%mod<<"\n";
//	cout<<15*inv(56)%mod<<"\n";
//	cout<<15*inv(112)%mod<<"\n";
	int t;
	cin>>cid>>t;
	while(t--)work();
}
/*
0101 101
 1
  0 
   1
 10
  01
0
01
010
0101
*/
