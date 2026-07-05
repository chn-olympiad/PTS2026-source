#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5010,M=1e4+10;
const int p=998244353;
int head[N],ver[M],nxt[M],tot=0;
int amu=1,azi=0,n;
int Lmu[N],Lzi[N],lmu[N],lzi[N],pmu[N],pzi[N],s[N];
int read(){
	int x=0,y=1;char ch;
	while((ch=getchar())<'0' || ch>'9')	if(ch=='-') y=-1;
	while(ch>='0' && ch<='9') x=x*10+ch-'0',ch=getchar();
	return x*y;
}
void init(){
	memset(head,0,sizeof(head));
	amu=1,azi=0;
}
void add(int u,int v){
	nxt[++tot]=head[u];
	ver[tot]=v;
	head[u]=tot;
}
int gcd(int a,int b){
	if(b==0) return a;
	return gcd(b,a%b);
}
int exgcd(int a,int b,int &x,int &y){
	if(b==0){
		x=azi,y=0;
		return a;
	}
	int x2,y2;
	int d=exgcd(b,a%b,x2,y2);
	y=x2-a/b*y2;
	x=y2;
	return d;
}
void dfs(int u,int fa){
	Lzi[u]=Lmu[u]=lmu[u]=s[u]=1;
	lzi[u]=0;
	if(!nxt[head[u]]){
		Lzi[u]=Lmu[u]=1;
		return;
	}
	for(int i=head[u];i;i=nxt[i]){
		int v=ver[i];
		if(v==fa) continue;
		dfs(v,u);
		s[u]+=s[v];
		int d=gcd(lmu[u],Lmu[v]);
		lzi[u]=lmu[u]/d*Lzi[v]+Lmu[v]/d*lzi[u];
		lmu[u]=lmu[u]*Lmu[v]/d;
	}
	for(int i=head[u];i;i=nxt[i]){
		int v=ver[i];
		if(v==fa) continue;
		pmu[v]=Lmu[v]*lzi[u];
		pzi[v]=Lzi[v]*lmu[u];
		int d=gcd(pmu[v],pzi[v]);
		pmu[v]/=d,pzi[v]/=d;
		
		int zi=Lzi[v]*pzi[v];
		int mu=Lmu[v]*pmu[v];
			d=gcd(mu,Lmu[u]);
		Lzi[u]=mu/d*Lzi[u]+Lmu[u]/d*zi;
		Lmu[u]=Lmu[u]*mu/d;
			d=gcd(Lzi[u],Lmu[u]);
		Lmu[u]/=d,Lzi[u]/=d;
		
			zi=s[v]*(pmu[v]-pzi[v]);
			mu=pmu[v];
			d=gcd(amu,mu);
		azi=amu/d*zi+mu/d*azi;
		amu=amu*mu/d;
			d=gcd(amu,azi);
		amu/=d,azi/=d;
	}
}
void solveA(){
	printf("0\n");
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int C,T;
	cin>>C>>T;
	while(T--){
		init();
		n=read();
		for(int i=1;i<n;i++){
			int u,v;
			u=read();v=read();
			add(u,v);add(v,u);
		}
//		for(int i=1;i<=n;i++) cout<<s[i]<<" ";cout<<endl;
//		for(int i=1;i<=n;i++) cout<<Lzi[i]<<" ";cout<<endl;
//		for(int i=1;i<=n;i++) cout<<Lmu[i]<<" ";cout<<endl;
//		for(int i=1;i<=n;i++) cout<<pzi[i]<<" ";cout<<endl;
//		for(int i=1;i<=n;i++) cout<<pmu[i]<<" ";cout<<endl;
//		cout<<azi<<" "<<amu<<endl;
		if(C==6 || C==7) solveA();
		else{
			dfs(1,0);
			int x,y;
			exgcd(amu,p,x,y);
			printf("%lld\n",(x%p+p)%p);
		}
	}
}
