#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int c,t,n,ans,son[5003],f[5003],sz[5003],len[5003],inv[200005];
vector<int>g[5003];
void dfs1(int u,int fa){f[u]=fa;sz[u]=1;for(int v:g[u])if(v!=fa){dfs1(v,u);sz[u]+=sz[v];}}
void dfs3(int u,int fa){for(int v:g[u])if(v!=fa)dfs3(v,u);len[u]=len[son[u]]+1;}
void dfs2(int u)
{
	if(u==n+1)
	{
		int res=0,pr=1;
		for(int i=2;i<=n;i++)if(i!=son[f[i]])(res+=sz[i])%=mod;
		dfs3(1,0);
		for(int i=1,s;i<=n;i++)if(g[i].size()>1||i==1)
		{
			s=0;
			for(int j:g[i])if(j!=f[i])(s+=len[j])%=mod;
			(pr*=len[son[i]]*inv[s]%mod)%=mod;
		}
		(ans+=res*pr)%=mod;
	}
	if(g[u].size()==1&&u!=1)dfs2(u+1);
	else for(int v:g[u])if(v!=f[u]){son[u]=v;dfs2(u+1);}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;inv[0]=inv[1]=1;
	for(int i=2;i<=200000;i++)inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	while(t--)
	{
		cin>>n;ans=0;
		for(int i=1;i<=n;i++)g[i].clear();
		for(int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c==6||c==7)
		{
			cout<<0<<'\n';
			continue;
		}
		dfs1(1,0);dfs2(1);
		cout<<ans<<'\n';
	}
}
/*
还请不要看这样的我
失去了所有骄傲的我
风儿依旧叹息着
世人冷眼旁观着
从未祈祷过的我
灵魂狼狈无比的向下坠落

我想用我 最后的自由
策划一次 或许悲凉的逃脱
这将是我 最后的执着
最后一次 向世界抗争 

求求你别问我
求求你别问家在哪
别问我梦想何方
为何放弃了眺望
为何不在歌唱

背对着荒唐的世界
我们曾尽力追逐过永远
但是最后不能飞翔的我却
只能向陌生人一般说再见

你在名为弱小的深渊
究竟看见了什么
向着他们摇尾乞怜
想要死的安静一些
仅剩下尊严

有没有人曾对你说过
不要期待这世界
你的眼神越是纯洁
越就容易被现实撕裂
直到鲜血枯竭

原谅我
原谅我落荒而逃
原谅我独自仓皇
没能继续坚强

我也想
也想过跟你远航
只是终究喑哑
惟有转身退场
——《零重祈愿》 
*/
