#include <bits/stdc++.h>
using namespace std;
#define il inline
namespace DYC{
namespace FastIO{
	const int LEN=1<<20;
	char buf[LEN],obuf[LEN],*p1=buf,*p2=buf,*p3=obuf;
	il char gc(){return p1==p2&&(p2=(p1=buf)+fread(buf,1,LEN,stdin),p1==p2)?EOF:*p1++;}
	il void flush(){fwrite(obuf,1,p3-obuf,stdout),p3=obuf;}
	il void pc(char x){p3-obuf==LEN?flush():void(),*p3++=x;}
	il void read(int &x){
		char ch=gc();x=0;
		while(ch< '0'||ch> '9')ch=gc();
		while(ch>='0'&&ch<='9')x=(x<<3)+(x<<1)+(ch^48),ch=gc();
	}
	il void read(int &x,auto &...y){read(x),read(y...);}
	il void write(int x){
		short top=0,stk[10];
		do stk[top++]=x%10,x/=10;while(x);
		while(top)pc(stk[--top]|48);
		pc('\n');
	}
}
using namespace FastIO;

const int N=5e3+5,M=1e4+5,P=998244353;
il int Mul(int a,int b){return 1ll*a*b%P;}
il void Dadd(int &a,int b){if((a+=b)>=P)a-=P;}
il void Ddel(int &a,int b){if((a-=b)< 0)a+=P;}
il void Dmul(int &a,int b){a=1ll*a*b%P;}

int cnt,head[N],nxt[M],to[M],inv[N];
int siz[N],ans[N],_dp[N],tmp[N];
int top[N],dep[N][N],dp[N][N];
il void AddEdge(int u,int v){
	nxt[++cnt]=head[u],to[cnt]=v,head[u]=cnt;
	nxt[++cnt]=head[v],to[cnt]=u,head[v]=cnt;
}
il void Dfs(int u,int f){
	int tot=0;ans[u]=siz[u]=1;
	for(int i=head[u],v;v=to[i],i;i=nxt[i])if(v!=f)
		tot++,Dfs(v,u),siz[u]+=siz[v];
	if(!tot)return dp[u][1]=1,dep[u][++top[u]]=1,void();
	for(int i=head[u],v;v=to[i],i;i=nxt[i])if(v!=f){
		int lsum=0,rsum=0;_dp[0]=1;
		for(int j=head[u],_v;_v=to[j],j;j=nxt[j])if(_v!=f&&_v!=v){
			for(int du=lsum;du<=rsum;du++)tmp[du]=_dp[du],_dp[du]=0;
			for(int du=lsum;du<=rsum;du++)if(tmp[du]){
				for(int d=1,dv;dv=dep[_v][d],d<=top[_v];d++)
					Dadd(_dp[du+dv],Mul(tmp[du],dp[_v][dv]));
			}
			lsum+=dep[_v][1],rsum+=dep[_v][top[_v]];
		}
		for(int du=lsum;du<=rsum;du++)if(_dp[du]){
			for(int d=1,dv;dv=dep[v][d],d<=top[v];d++){
				int k=Mul(Mul(_dp[du],inv[du+dv]),Mul(dv,dp[v][dv]));
				Dadd(dp[u][dv+1],k),Ddel(ans[v],k);
			}
		}
		for(int du=lsum;du<=rsum;du++)_dp[du]=0;
	}
	for(int du=1;du<=siz[u];du++)if(dp[u][du])dep[u][++top[u]]=du;
}

int n,ret;
il void Run(){
	read(n),ret=cnt=0;
	for(int i=1,u,v;i<n;i++)
		read(u,v),AddEdge(u,v);
	Dfs(1,0),ans[1]=0;
	for(int u=1;u<=n;u++)
		Dadd(ret,Mul(siz[u],ans[u]));
	write(ret);
	for(int u=1;u<=n;u++){
		for(int du:dep[u])dp[u][du]=0;
		head[u]=ans[u]=top[u]=0;
	}
}

int c,T;
il void main(){
	freopen("recollector.in" ,"r",stdin );
	freopen("recollector.out","w",stdout);
	n=5000,inv[1]=1;
	for(int i=2;i<=n;i++)inv[i]=P-Mul(P/i,inv[P%i]);
	for(read(c,T);T;T--)Run();
}}
int main(){DYC::main(),DYC::flush();}

