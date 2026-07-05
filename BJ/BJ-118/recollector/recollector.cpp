#include <bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 998244353;
int readd(){
	char c=getchar();int f=0,fu=1;
	while(c!='-'&&(c<'0'||c>'9'))c=getchar();
	if(c=='-')fu=-1,c=getchar();
	while(c>='0'&&c<='9')f=f*10+c-'0',c=getchar();
	return f*fu;
}void output(int x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)output(x/10);
	putchar(x%10+'0');
}
int ksm(int x,int p){
	if(!p)return 1;
	int f=ksm(x,p/2);
	f=f*f%MOD;
	if(p&1)f=f*x%MOD;
	return f;
}
int c,t,n,l[30],sum[30],p[30],fat[30],siz[30],ans;
vector<int> g[5005],rec;
void dfs1(int nw,int fa){
	int js1=0,js2=0;
	l[nw]=1,fat[nw]=fa,siz[nw]=1;
	for(auto f:g[nw]){
		if(f==fa)continue;
		dfs1(f,nw);
		siz[nw]+=siz[f];
		js1+=l[f]*l[f]%MOD,js2=(js2+l[f])%MOD;
	}
	l[nw]+=js1*ksm(js2,MOD-2)%MOD,l[nw]%=MOD;
	sum[nw]=js2;
	for(auto f:g[nw]){
		if(f==fa)continue;
		p[f]=l[f]%MOD*ksm(sum[nw],MOD-2)%MOD;
	}
}
void qpl(int dep,int sum,int gl){
	if(dep==n+1){
		ans+=sum*gl%MOD,ans%=MOD;
		return ;
	}
	if(g[dep].size()==1&&g[dep][0]==fat[dep]){
		qpl(dep+1,sum,gl);
		return ;
	}
	for(auto f:g[dep]){
		if(f==fat[dep])continue;
		qpl(dep+1,sum+siz[dep]-siz[f]-1,gl*p[f]%MOD);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=readd(),t=readd();
	while(t--){
		n=readd();
		for(int i = 1;i<=n;++i)g[i].clear();
		int u,v;
		for(int i = 1;i<n;++i){
			u=readd(),v=readd();
			g[u].push_back(v),g[v].push_back(u);
		}
		if(c<=-2){
			ans=0;
			dfs1(1,0);
			qpl(1,0,1);
			// for(int i = 1;i<=n;++i)cout<<l[i]<<' ';
			// cout<<'\n';
			// for(int i = 1;i<=n;++i)cout<<sum[i]<<' ';
			// cout<<'\n';
			// for(int i = 1;i<=n;++i)cout<<p[i]<<' ';
			// cout<<'\n';
			cout<<ans<<'\n';
		}else cout<<"0\n";
	}
	return 0;
}
/*
g++ recollertor.cpp -O2 -static -std=gnu++14 -o recollector
*/