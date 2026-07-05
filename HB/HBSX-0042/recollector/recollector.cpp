#include<bits/stdc++.h>
using namespace std;
long long c,t,mod=998244353,fa[100050],n,size[100500],depth[100050],fenzi,fenmu,ans;
struct fym{
	long long fenzi1,fenzi2,fenmu1,fenmu2;
}a[100050];
long long qpow(long long base,long long fang){
	long long x=1; long long bas=base;
	while(fang){
		if(fang%2==1) x=x*bas%mod;
		bas=bas*bas%mod; fang/=2;
	}
	return x;
}
long long gcd(long long x,long long y){
	if(x<y) swap(x,y);
	if(y==0) return max(1LL,x);
	return gcd(y,x%y);
}
vector<int>q[100500];
vector<int>d[100050];
void build(int x,int fu){
	fa[x]=fu; size[x]=1;
	depth[x]=depth[fu]+1;
	for(int i=0;i<(int)q[x].size();i++){
		if(q[x][i]==fu) continue;
		build(q[x][i],x); size[x]+=size[q[x][i]];
	}
	return;
}
void solve1(int x){
	for(int i=0;i<(int)d[x].size();i++){
		long long fen1=0; long long fen2=1; long long hao=d[x][i];
		a[hao].fenzi1=1; a[hao].fenmu1=1;
		for(int j=0;j<(int)q[hao].size();j++){
			if(q[hao][j]==fa[hao]) continue;
			fen1=fen1*a[q[hao][j]].fenmu1+fen2*a[q[hao][j]].fenzi1;
			fen2=fen2*a[q[hao][j]].fenmu1;
			long long kkk=gcd(fen1,fen2); 
			fen1/=kkk; fen2/=kkk;
		}
		for(int j=0;j<(int)q[hao].size();j++){
			if(q[hao][j]==fa[hao]) continue;
			long long ww=q[hao][j];
			long long fen3=a[ww].fenzi1; long long fen4=a[ww].fenmu1;
			fen3=fen1*fen4-fen3*fen2; fen4=fen1*fen4;
			long long www=gcd(fen3,fen4);
			fen3/=www; fen4/=www;
			a[ww].fenzi2=fen3; a[ww].fenmu2=fen4;
		}
		for(int j=0;j<(int)q[hao].size();j++){
			if(q[hao][j]==fa[hao]) continue;
			long long fen5=0; long long fen6=1;
			fen5=fen2*a[q[hao][j]].fenzi1*a[q[hao][j]].fenzi1;
			fen6=fen1*a[q[hao][j]].fenmu1*a[q[hao][j]].fenmu1;
			long long www=gcd(fen5,fen6); 
			fen5/=www; fen6/=www;
			a[hao].fenzi1=a[hao].fenzi1*fen6+a[hao].fenmu1*fen5;
			a[hao].fenmu1=a[hao].fenmu1*fen6;
			long long wwww=gcd(a[hao].fenzi1,a[hao].fenmu1);
			a[hao].fenzi1/=wwww; a[hao].fenmu1/=wwww;
		}
	}
	return;
}
void dfs(int hao,long long fen1,long long fen2){
	fenzi=fenzi*fen2+fenmu*fen1;
	fenmu=fen2*fenmu;
	long long kkk=gcd(fenzi,fenmu);
	fenzi/=kkk; fenmu/=kkk;
	for(int i=0;i<(int)q[hao].size();i++){
		if(q[hao][i]==fa[hao]) continue;
		long long fen3=a[q[hao][i]].fenzi2; long long fen4=a[q[hao][i]].fenmu2;
		fen3=fen3*fen2+fen4*fen1; fen4=fen4*fen2;
		long long kkk=gcd(fen3,fen4);
		fen3/=kkk; fen4/=kkk;
		dfs(q[hao][i],fen3,fen4);
	} 
	return;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n; fenzi=0; fenmu=1; 
		for(int i=1;i<=n-1;i++){
			int u,v; cin>>u>>v;
			q[u].push_back(v); q[v].push_back(u);
		}
		build(1,0);
		for(int i=1;i<=n;i++) d[depth[i]].push_back(i);
		for(int i=n;i>=1;i--){
			if(!d[i].size()) continue;
			solve1(i); 
		}
		dfs(1,0LL,1LL);
		ans=fenzi%mod*qpow(fenmu%mod,mod-2)%mod;
		cout<<ans<<endl;
		for(int i=1;i<=n;i++) d[i].clear();
		for(int i=1;i<=n;i++) q[i].clear();
	}
	return 0;
}
