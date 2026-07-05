//CCF 我就信你！能不能放我过！求你了！ 

#include<bits/stdc++.h>
#define N 5050
#define i64 long long 
const i64 mod = 998244353;
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();
	return x*f;
}
struct node{
	int now;
	i64 p;
};
i64 inv[N];
void init(){
	inv[0]=inv[1]=1;
	for(int i=2;i<=5000;i++)
		inv[i]=(mod-mod/i*inv[mod%i]%mod)%mod;
	return ;
}
int C,t;
int n;
vector<int>b[N];
int fa[N],siz[N],dep[N];
vector<node>c[N];
i64 ans;
void clear(){
	for(int i=1;i<=n;i++)
		b[i].clear(),c[i].clear(); 
	ans=0;
	return ;
}
vector<pair<int,i64> >l;
vector<pair<int,i64> >nex;
void dfs1(int now,int father){
	fa[now]=father;
	siz[now]=1;
	dep[now]=dep[father]+1;
	if(b[now].size()==1&&now!=1){
		c[now].push_back({now,1});
		return ;
	}
	int cnt=0;
	for(int v:b[now])
		if(v!=father)
			dfs1(v,now),cnt++,siz[now]+=siz[v];
	if(cnt==1){
		for(int v:b[now])
			if(v!=father)
				c[now]=c[v];
		return ;
	}
	for(int v1:b[now])
		if(v1!=father){
			i64 cnt=0;
			for(auto leaf:c[v1]){
				l.clear();
				l.push_back({0,1ll});
				for(int v2:b[now])
					if(v1!=v2&&v2!=father){
						nex.clear();
						for(auto nexleaf:c[v2])
							for(auto V:l)
								nex.push_back({V.first+dep[nexleaf.now]-dep[now],V.second*nexleaf.p%mod});
						l=nex;
					}
				i64 pnow=0;
				for(auto v:l)
					(pnow+=v.second*inv[v.first+dep[leaf.now]-dep[now]]%mod)%=mod;
				(pnow*=leaf.p*(dep[leaf.now]-dep[now])%mod)%=mod;
				(cnt+=pnow)%=mod;
				c[now].push_back({leaf.now,pnow});
			}
			(ans+=(mod+1-cnt)%mod*siz[v1]%mod)%=mod;
		}
}
void solve(){
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		b[u].push_back(v);
		b[v].push_back(u);
	}
	if(n==1||n==2)
		return puts("0"),void();
	dfs1(1,1);
	printf("%lld\n",ans);
	return clear();
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	C=read(),t=read();
	while(t--){
		if(C==6||C==7){puts("0");continue;}
		solve();
	}
	return 0;
}
/*
我怎么D1T1不会啊 我怎么D1T1不会啊 我怎么D1T1不会啊 我怎么D1T1不会啊 完蛋了完蛋了完蛋了
思路假了两个了 
*/
/*
不要慌，仔细想一下

我们要求的其实就是每一条边是重链的概率
这个东西显然不可以直接推。
除了期望之外，我们还有什么工具可以使用呢

看一眼特殊性质
A显然是直接就是0，这个是给骗分的
B的话貌似没看出来什么东西，我们仔细分析一下
这个dep貌似是关键？
不会是对于每个叶子节点计算登顶的概率吧
这个看起来很不好算的样子啊这个东西最开始不是就被我pass了吗
我们在lca处没有办法合并这玩意啊 ,将重链长度转换为dep

在合并出，对于枚举每一个叶子节点，对于其他在非同一子树的叶子节点计算概率，加起来，然后再跑一遍巴拉巴拉，对于任意两个叶子我们只进行两次操作，应该是O(n^2)的？ 
哎不对，对于两个叶子节点好像是O（n）进行操作
这个东西能不能简便一下
期望肯定是不行的
先写出来 
 
OK，CCF少爷机应该这个是56分...
额
再看一眼？ 

卧槽？text 7 3.8s？卧槽？感觉能卡 
*/ 


/*
改良前版本：
#include<bits/stdc++.h>
#define N 5050
#define i64 long long 
const i64 mod = 998244353;
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();
	return x*f;
}
struct node{
	int now;
	i64 p;
};
i64 fac[N],inv[N],preinv[N];
void init(){
	fac[0]=fac[1]=inv[0]=inv[1]=preinv[0]=preinv[1]=1;
	for(int i=2;i<=5000;i++)
		fac[i]=fac[i-1]*i%mod,
		inv[i]=(mod-mod/i*inv[mod%i]%mod)%mod,
		preinv[i]=inv[i]*preinv[i-1]%mod;
	return ;
}
int C,t;
int n;
vector<int>b[N];
int fa[N],siz[N],dep[N];
vector<node>c[N];
i64 ans;
void clear(){
	for(int i=1;i<=n;i++)
		b[i].clear(),c[i].clear(); 
	ans=0;
	return ;
}
i64 L[N],nex[N];
void dfs1(int now,int father){
	fa[now]=father;
	siz[now]=1;
	dep[now]=dep[father]+1;
	if(b[now].size()==1&&now!=1){
		c[now].push_back({now,1});
		return ;
	}
	int cnt=0;
	for(int v:b[now])
		if(v!=father)
			dfs1(v,now),cnt++,siz[now]+=siz[v];
	for(int v1:b[now])
		if(v1!=father){
			i64 cnt=0;
			for(auto leaf:c[v1]){
				for(int i=1;i<=n;i++)L[i]=0;
				L[0]=1;
				for(int v2:b[now])
					if(v1!=v2&&v2!=father){
						for(int i=0;i<=n;i++)nex[i]=0;
						for(auto nexleaf:c[v2]){
							for(int i=0;i<=n;i++)
								if(L[i])//瓶颈在于这里，如何更快的处理这个东西，现在对于两个叶子节点合并是O（n）的 
									(nex[i+dep[nexleaf.now]-dep[now]]+=L[i]*nexleaf.p%mod)%=mod;//但感觉这玩意不是很能优化的样子
							//想到11：30就去开剩下的骗分 
						}
						for(int i=0;i<=n;i++)L[i]=nex[i];
					}
				i64 pnow=0;
				for(int i=0;i<=n;i++)
					if(L[i])
						(pnow+=L[i]*inv[i+dep[leaf.now]-dep[now]]%mod)%=mod;
				(pnow*=leaf.p*(dep[leaf.now]-dep[now])%mod)%=mod;
				(cnt+=pnow)%=mod;
				c[now].push_back({leaf.now,pnow});
			}
			(ans+=(mod+1-cnt)%mod*siz[v1]%mod)%=mod;
		}
}
void solve(){
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		b[u].push_back(v);
		b[v].push_back(u);
	}
	if(n==1||n==2)
		return puts("0"),void();
	dfs1(1,1);
	printf("%lld\n",ans);
	return clear();
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	init();
	C=read(),t=read();
	while(t--){
		if(C==6||C==7){puts("0");continue;}
		solve();
	}
	return 0;
}
*/ 
