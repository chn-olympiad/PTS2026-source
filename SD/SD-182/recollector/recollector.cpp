#include<bits/stdc++.h>
using namespace std;
#define int long long

const int mod = 998244353;
const int maxn = 5010;

int f[maxn][maxn];
int qpow(int a,int b)
{
	int res = 1;
	while(b)
	{
		if(b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}

int ans,p,l[22],n;
bool vis[22];
vector<int> G[maxn];

void dfs(int u,int fa)
{
	int cnt = 0; l[u] = 1;
	int tt = 0;
	for(int v : G[u]) if(v != fa)
	{
		dfs(v,u);
		tt += l[v];
		if(vis[v]) 
		{
			cnt++;
			l[u] = l[v] + 1;
		}
	}
	
	if(cnt >= 2) p = 0;
	if((u == 1 || G[u].size() != 1) && cnt == 0) p = 0;
	
	int inv = qpow(tt,mod - 2);
	for(int v : G[u]) if(v != fa) 
	{
		int pp = inv * l[v];
		if(vis[v]) p = p * pp % mod;
		else p = p * (mod + 1 - pp) % mod;
	}
}
//
//int check()
//{
//	p = 1;
//	dfs(1,0);
//	for(int i = 1;i <= n;i++) cout << vis[i] << " ";
//	cout << "\n";
//	cout << p << "\n";
//	return 0;
//}
//
//void sol(int pos)
//{
//	if(pos > n)
//	{
//		ans += check();
//		return;
//	}
//	
//	if(pos != 1)
//	{
//		vis[pos] = 0;
//		sol(pos + 1);
//	}
//	vis[pos] = 1;
//	sol(pos + 1);
//}

void solut()
{
	return;
}

void solve_std()
{
	cin >> n;
	for(int u,v,i = 1;i < n;i++) 
	{
		cin >> u >> v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
//	sol(1);
	solut();
	cout << ans << "\n";
	return;
}

signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int c,T;
	cin >> c >> T;
	if(c == 6 || c == 7) while(T--) cout << 0 << "\n";
//	else solve_std();
	return 0;
}

/*
可能 NOIP 以后就一直在想很多东西
总结一下感觉，NOIP 以前的时间都是完全投入的训练的，可以毫不迟疑的肯定的说自己一直都有在认真加训
NOIP 之后不一样了，或许是觉得确实没有天赋、觉得太晚了，亦或者是觉得这一切都不公平，觉得这一切随机性太大了，一直在纠结当时 NOIP 场上为什么就没判重复的数最后导致了现在的一切
或许当时调出来，一切都会是另一个结局
但是或许这个过程，也是 OI 能交给我们最深刻的东西
总而言之，或许这几个月都比较空虚吧，感觉可能确实没有全身心在加练，整个人也都变了
无所谓了 

感觉上来开 T2 是个很不明智的选择
开了一个多小时才发现从做法到暴力全假了

转移类似一个 dij 导致几乎没法输出方案
而且非常难写 

这时候也没有做好策略，直接就去冲 T1 了
想到对每条边单独计算贡献之后也没有想出来一个合理的做法

最后还剩 2h 的时候太想把 T1 写出来了，想到那个 dp 之后直接开始搞，没想过写不出来要怎么办

最后写出来挂了，比样例小 2，也没法调，最后暴力也挂了

时间分配太不对了，总归还是这段时间太摆了，受到 S 和 NOIP 影响太大了，一直纠结这些事情
可能后面不能打了也不是件坏事，或许还更能让我去好好静下心来加练

最后所有提写个最低档暴力就走了，显然是进队无望了

其实看到 T1 是个概率期望就觉得坏了，毕竟几乎没怎么专门练过这东西，甚至可以说没做过几个和概率有关的提
碰到了 pigsyy KSCD 和 lsxhyyds 希望他们都能进队

最归根到底就是没安排好时间，之前的省选模拟赛不写暴力，导致自己不清楚写暴力调要花费这么多时间
所以以为时间很充足
实际上写了想完 T2 假做法就已经一个半小时了，开出来 T1 dp 的时候已经 3.5h 了，最后才发现假了

明年再来，要沉下心来从基础开始加练了 
*/ 
