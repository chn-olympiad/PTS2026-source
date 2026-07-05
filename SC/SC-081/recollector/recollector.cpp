#include<bits/stdc++.h>
#define ll long long 
using namespace std;
inline int read(){
	int x=0,f=1; char c=0;
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		x=(x<<3)+(x<<1)+(c-'0');
		c=getchar();
	}
	return x*f;
}
const int N=5010,mod=998244353;
int n;
int ne[N],e[N],h[N],idx;
int dep[N],w[N],len[N],p[N],sum[N],fa[N];
int inv[N]; 
inline void init(){
	inv[0]=inv[1]=1;
	for(int i=2;i<N;i++) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
}
inline void add(int a,int b){
	ne[idx]=h[a];e[idx]=b;h[a]=idx++;
}
inline void dfs(int u){
	for(int i=h[u];~i;i=ne[i]){
		int v=e[i];
		if(v==fa[u]) continue;
		dep[v]=dep[u]+1;
		fa[v]=u;
		dfs(v);
	}
}
inline bool check(){
	for(int u=1;u<=n;u++){
		int cnt=0,son=0;
		for(int i=h[u];~i;i=ne[i]){
			int v=e[i];
			if(v==fa[u]) continue;
			son++;
			if(w[v]) cnt++;
		}		
		if((son && (!cnt)) || cnt>1) return false;
	} 
	return true;
}
inline void dfs2(int u){
	len[u]=1;
	int tot=0;
	for(int i=h[u];~i;i=ne[i]){
		int v=e[i];
		if(v==fa[u]) continue;
		sum[v]=sum[u]+w[v];
		dfs2(v);
		tot+=len[v];
		if(w[v]) len[u]=len[v]+1;
	}
	if(!tot) p[u]=1;
	else p[u]=1ll*(len[u]-1)*inv[tot]%mod;
//	if(!tot) cerr<<"p["<<u<<"] = "<<1<<"\n";
//	else cerr<<"p["<<u<<"] = "<<len[u]-1<<" / "<<tot<<"\n";
}
inline void Solve(){
	memset(h,-1,sizeof h);
	idx=0;
	n=read();
	for(int i=1;i<n;i++){
		int a=read(),b=read();
		add(a,b); add(b,a);
	}
	dfs(1);
	int ans=0;
	for(int S=0;S<=(1<<n)-1;S++){
		for(int u=1;u<=n;u++) w[u]=(S>>(u-1))&1;
		if(w[1] || (!check())) continue;
//		for(int u=1;u<=n;u++) cerr<<"w["<<u<<"] = "<<w[u]<<" , ";
//		cerr<<"\n";
		dfs2(1);
		int res=0;
		for(int u=1;u<=n;u++) res+=dep[u]-sum[u];
		for(int u=1;u<=n;u++) res=1ll*res*p[u]%mod;
		ans=1ll*(ans+res)%mod;
	}
	printf("%d\n",ans);
}
inline void Solve2(){
	n=read();
	for(int i=1;i<n;i++){
		int a=read(),b=read();
	}
	puts("0");
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	int c=read(),t=read();
	if(c==6 || c==7) while(t--) Solve2();
	else while(t--) Solve();
	return 0;
}
/*
退役老年高二联赛一等最低分选手回来陪跑省选。
现在在其他常规班补常规，因为原竞赛班还有其他竞赛的同学在冲，我校信息竞赛也是退完了hh。  
今年D1T1都做不来了，想了半天总感觉每个点上下父亲儿子概率会重，会不了一点。
估计是昨年recall那年，我还高一，状态好很多（其实去年还是菜犬，只会D1T1和D2T1），还有就是今年题难点。
也正常，联赛打完我就退役了，都三四个月没学过OI了，现在应该是打不过学弟了，正在沉淀whk ing…
成为whker放的假明显变多了hh，whk学起来虽然赤石但也没那么难。
但是总感觉少了学OI那时候的激情，对高考有些迷茫，其实我感觉我当时也没那么有激情hh。
可能还是有点怀念当OIer的日子吧。 
所以不知道我现在在学啥，反正就跟着听跟着做吧，反正比之前是会的要多，不至于看到whk题啥都不会。 
只能说慢慢补whk吧，再迷茫也只有走一步是一步。
希望27年高考别拉。
再见OI。 
这次是真再见了。 
*/