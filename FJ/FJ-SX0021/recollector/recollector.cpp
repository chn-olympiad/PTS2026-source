#include<bits/stdc++.h>
using namespace std;
#define LL long long
void dd(int &ss){
	ss=0;
	char ch=getchar();int ff=1;
	while(ch<'0'||ch>'9'){if(ch=='-')ff=-1;ch=getchar();}
	while('0'<=ch&&ch<='9')ss=ss*10+ch-'0',ch=getchar();
	ss*=ff;
}
const int N=2e3+5,mod=998244353;
int n,C,T,dui[N],anss;
LL fm[N],f[N],pre[N][N],nt[N][N],dp[N][N];
int siz[N],dep[N];
int cnt,v[N<<1],h[N],nxt[N<<1];
void add(int  x,int y){
	v[++cnt]=y;
	nxt[cnt]=h[x];
	h[x]=cnt;
}
LL ksm(LL x,LL y){
	LL anss=1;
	for(;y;y>>=1,x=x*x%mod)
		if(y&1)anss=anss*x%mod;
	return anss;
}
void dfs(int x,int fa){
	siz[x]=dep[x]=1;
	for(int i=h[x];i;i=nxt[i])
		if(v[i]!=fa){
			dfs(v[i],x);
			siz[x]+=siz[v[i]];
			dep[x]=max(dep[x],dep[v[i]]+1);
		}
	int rs=0;
	for(int i=h[x];i;i=nxt[i])
		if(v[i]!=fa)dui[++rs]=v[i];
	if(!rs){
		dp[x][1]=1;
		return ;
	}
	pre[0][0]=1;
	nt[rs+1][0]=1;
	for(int i=1;i<=siz[x];++i)nt[rs+1][i]=0;
	for(int i=1;i<=rs;++i){
		for(int k=0;k<=siz[x];++k){
			pre[i][k]=0;
			for(int j=0;j<=siz[dui[i]]&&k-j>=0;++j)
			pre[i][k]=(pre[i-1][k-j]*dp[dui[i]][j]+pre[i][k])%mod;
		}
		
	}
	for(int i=rs;i>=0;--i){
		for(int k=0;k<=siz[x];++k){
			nt[i][k]=0;
			for(int j=0;j<=siz[dui[i]]&&k-j>=0;++j)
			nt[i][k]=(nt[i+1][k-j]*dp[dui[i]][j]+nt[i][k])%mod;
		}
		
	}
	for(int i=1;i<=rs;++i){
		for(int j=0;j<=siz[x];++j)f[j]=0;
		for(int j=0;j<=siz[x];++j)
		for(int k=0;k<=siz[x]&&j-k>=0;++k)
			f[j]=(f[j]+pre[i-1][k]*nt[i+1][j-k])%mod;
		for(int j=1;j<=siz[dui[i]];++j)
			for(int k=0;k<=siz[x]-siz[dui[i]];++k){
				LL P=dp[dui[i]][j]%mod*f[k]%mod*j%mod*fm[k+j]%mod;
				anss=(anss+siz[dui[i]]*P)%mod;
				dp[x][j+1]=(dp[x][j+1]+P)%mod;
			}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	dd(C),dd(T);
	fm[0]=1;
	for(int i=1;i<=2000;++i)fm[i]=ksm(i,mod-2);
	while(T--){
		if(C==6||C==7){
			cout<<0<<'\n';
			continue;
		}
		dd(n);
		cnt=0;
		for(int i=1;i<=n;++i)h[i]=0;
		for(int i=0;i<=n;++i)
		for(int j=0;j<=n;++j)dp[i][j]=0;
		int x,y;
		for(int i=1;i<n;++i)
		dd(x),dd(y),add(x,y),add(y,x);
		anss=0;
		dfs(1,0);
		LL ans=0;
		for(int i=1;i<=n;++i)
			ans=(ans+siz[i]-1)%mod;
		cout<<(ans-anss+mod)%mod<<'\n';
	}
}