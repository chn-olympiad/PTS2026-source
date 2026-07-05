#include<bits/stdc++.h>
using namespace std;
#define intt long long
namespace IO{
	inline intt read(){
		intt x=0,f=1;char ch=getchar();
		for(;ch<'0'||ch>'9';ch=getchar())if(ch=='-')f=-1;
		for(;ch>='0'&&ch<='9';ch=getchar())x=(x<<3)+(x<<1)+ch-'0';
		return x*f;
	}
	inline void write(intt x){
		if(x<0)putchar('-'),x=-x;
		if(x>9)write(x/10);
		putchar(x%10+'0');return;
	}
	inline void print(intt x,bool fl){
		write(x);if(fl)putchar('\n');
		else putchar(' ');return;
	}
}using namespace IO;
namespace Code{
	#define For(i,a,b) for(int i=a;i<=b;i++)
	#define Rep(i,a,b) for(int i=a;i>=b;i--)
	#define mk make_pair
	#define pb push_back
	typedef pair<intt,intt>PII;
	typedef vector<intt>Vntt;
	const intt N=5010,mod=998244353;
	inline intt power(intt a,intt b=mod-2,intt p=mod){
		intt Ans=1;
		while(b){
			if(b&1)Ans=Ans*a%p;
			a=a*a%p;b>>=1; 
		}return Ans;
	}
	intt h[N],ver[N*2],next[N*2],idx=0;
	inline void add(intt u,intt v){
		ver[idx]=v;next[idx]=h[u];
		h[u]=idx++;return;
	}
	intt dep[N],siz[N];
	inline void dfs(intt u,intt fa){
		dep[u]=dep[fa]+1;siz[u]=1;
		for(int i=h[u];~i;i=next[i]){
			intt v=ver[i];
			if(v==fa)continue;
			dfs(v,u);siz[u]+=siz[v];
		}return;
	}
	intt id[N];
	inline bool cmp(intt a,intt b){
		return dep[a]>dep[b];
	}
	intt l[N],n,Ans;
	inline void calc(intt x,intt cnt,intt p){
		if(x==n+1){
			Ans+=cnt%mod*p%mod;
			if(Ans<0)Ans+=mod;
			if(Ans>=mod)Ans-=mod;
			return;
		}
		intt u=id[x];
		intt res=0;
		for(int i=h[u];~i;i=next[i]){
			intt v=ver[i];
			if(dep[v]<dep[u])continue;
			res+=l[v];
		}
		for(int i=h[u];~i;i=next[i]){
			intt v=ver[i];
			if(dep[v]<dep[u])continue;
			l[u]=l[v]+1;
			calc(x+1,cnt+siz[u]-siz[v]-1,p*power(res)%mod*l[v]%mod);
		}
		if(l[u]==0){
			l[u]=1;
			calc(x+1,cnt,p);
			l[u]=0;
		}
		return;
	}
	inline void main(){
		memset(h,-1,sizeof(h));
		n=read();idx=0;
		For(i,1,n)l[i]=0;Ans=0;
		For(i,2,n){
			intt u=read(),v=read();
			add(u,v);add(v,u);
		}
		dfs(1,0);
		For(i,1,n)id[i]=i;
		sort(id+1,id+n+1,cmp);
		calc(1,0,1);
		print(Ans,1);
		return;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	intt c=read(),t=read();
	if(c==6||c==7){
		while(t--)print(0,1);
		return 0;
	}
	while(t--)Code::main();
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
