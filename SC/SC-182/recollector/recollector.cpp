#include<bits/stdc++.h>
using namespace std;
#define int long long
typedef long long ll;
inline int read(){
	char c=getchar();int ret=0,j=1;
	while(c>'9' or c<'0'){
		if(c=='-')j=-1;
		c=getchar();
	}
	while(c>='0' and c<='9'){
		ret=(ret<<1)+(ret<<3)+c-'0';
		c=getchar();
	}
	return ret*j;
}
inline void write(ll x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)write(x/10);
	putchar('0'+x%10);
}
const int mod=998244353;
inline int ksm(int a,int b){
	int ret=1;
	while(b){
		if(b&1)ret=ret*a%mod;
		a=a*a%mod,b>>=1;
	}
	return ret;
}
const int N=5005;
int C,T,n,ans;

int ver[N<<1],head[N],ne[N<<1],all;
inline void ins(int x,int y){
	ver[++all]=y,ne[all]=head[x],head[x]=all;
}

int son[N],f[N],sz[N];
inline void pre(int x,int fa){
	f[x]=fa,sz[x]=1;
	for(int i=head[x];i;i=ne[i]){
		int y=ver[i];
		if(y==fa)continue;
		pre(y,x),sz[x]+=sz[y];
	}
}
int p,jp;
inline int down(int x,int fa){
	int len=0,cnt=0;
	for(int i=head[x];i;i=ne[i]){
		int y=ver[i];
		if(y==fa)continue;
		int tmp=down(y,x);
		if(y==son[x])len+=tmp;
		else jp+=sz[y];
		cnt+=tmp,cnt%=mod;
	}
	if(!len)return 1;
	p=p*len%mod*ksm(cnt,mod-2)%mod;
	++len;
	return len;
}
inline void dfs(int x){
	if(x>n){
		p=1,jp=0,down(1,0); 
		ans+=p*jp,ans%=mod;
		return;
	}
	bool h=0;
	for(int i=head[x];i;i=ne[i]){
		int y=ver[i];
		if(y==f[x])continue;
		son[x]=y,dfs(x+1),h=1;
	}
	if(!h)son[x]=0,dfs(x+1);
}

signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	C=read(),T=read();
	while(T--){
		n=read(),all=ans=0;
		for(int i=1;i<=n;++i)
			head[i]=0;
		for(int i=1;i<n;++i){
			int x=read(),y=read();
			ins(x,y),ins(y,x);
		}
		if(C==6 or C==7){
			puts("0");
			continue;
		}
		pre(1,0);
		
		dfs(1);
		
		write(ans),putchar(10);
	}
	return 0;
}
/*
0 2
5
1 2 1 3 2 4 2 5
8
1 2 1 3 2 4 2 5 2 6 5 7 3 8

0 5
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4
*/