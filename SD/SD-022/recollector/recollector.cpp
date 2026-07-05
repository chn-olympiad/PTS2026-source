#include<bits/stdc++.h>
using namespace std;
using ll=long long;
namespace Elaina{
	const ll mod=998244353;
	vector<int>g[5005];
	int fa[5005],sz[5005];
	ll inv[5005],f[5005][5005],c[5005],ans;
	ll qp(ll b,ll k){
		ll ans=1;
		while(k){
			if(k&1)ans=ans*b%mod;
			b=b*b%mod;
			k>>=1;
		}
		return ans;
	}
	void init(){
		for(int i=1;i<=5000;i++)inv[i]=qp(i,mod-2);
	}
	void dfs(int u){
		sz[u]=1; 
		int cnt=0;
		for(auto v:g[u]){
			if(v!=fa[u]){
				fa[v]=u;
				dfs(v);
				cnt++;
				sz[u]+=sz[v];
			}
		}
		for(auto v:g[u]){
			if(v==fa[u])continue;
			for(int i=0;i<=sz[u];i++)c[i]=0;
			c[0]=1;
			for(auto w:g[u]){
				if(w==fa[u]||w==v)continue;
				for(int i=sz[u];i>=0;i--){
					c[i]=0;
					for(int j=1;j<=min(i,sz[w]);j++){
						c[i]=(c[i]+c[i-j]*f[w][j])%mod;
					}
				}
			}
			//for(int i=0;i<=sz[u];i++)cout<<u<<' '<<v<<' '<<i<<' '<<c[i]<<'\n'; 
			ll pr=0;
			for(int i=1;i<=sz[v];i++){
				ll s=0;
				for(int j=0;j<sz[u]-sz[v];j++){
					s+=f[v][i]*c[j]%mod*i%mod*inv[i+j]%mod;
				}
				f[u][i+1]=(f[u][i+1]+s)%mod;
				pr=(pr+s)%mod;
			}
			//cout<<u<<' '<<v<<' '<<pr<<'\n';
			ans=(ans+(1-pr+mod)%mod*sz[v]%mod)%mod;
		}
		if(!cnt){
			f[u][1]=1;
		}
	}
	void solve(int tc){
		int n;
		cin>>n;
		ans=0;
		for(int i=1;i<=n;i++)g[i].clear();
		for(int i=1;i<=n;i++){
			fa[i]=sz[i]=0;
			for(int j=1;j<=n;j++)f[i][j]=0;
		}
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1);
		//for(int i=1;i<=n;i++){
		//	for(int j=1;j<=sz[i];j++)cout<<i<<' '<<j<<' '<<f[i][j]<<'\n';
		//}
		cout<<ans<<'\n';
	}
	void main(){
		freopen("recollector.in","r",stdin);
		freopen("recollector.out","w",stdout);
		ios::sync_with_stdio(0);cin.tie(0);
		init();
		int tc,T;
		cin>>tc>>T;
		while(T--)solve(tc);
	}
}
signed main(){
	Elaina::main();
}
//我常常追忆过去。
//...
//我该在哪里停留？我问我自己。 

//recall replace recollector

//以下是游记 
//Win@2026SX_Day1#AK!
//T1怎么是追忆续作
//T2怎么是01串串
//T3怎么是construction
//我要爆0了
//8:31
//T1像树形dp啊 
//8:35 
//应该可以期望转计数 
//完了我不会counting 
//8:42
//可以直接dp吧？维护每个节点的期望重链长度
//感觉像假的，不管了先写一下 
//应该是假的
//有个想法
//期望转计数，count一下对于每个节点，f[u][j]表示u所在的重链长度为j的方案数 
//但是要求的是轻边的期望条数这还是维护不了啊
//尝试f[u][v]表示节点u选择节点v作为重儿子的方案数
//似乎转移不了
//可以两个f一起转移吗
//似乎很有希望
//每个节点应该还要维护一个期望重链长度
//感觉不行啊这样转移不了
//先看其他题了
//8:56
//t3暴力是简单的，m=1也简单
//怎么3题最大的n才5000 
//9:02
//t3怎么有两个奇怪的特殊性质B和C
//一般来说遇到这种特殊性质都是很启发的
//这题是不是要用deque啊
//测试一下
//9:05
//我好像想到一个t1 n^4的思路
//但是n^4和2^n一个分啊
//9:07
//测试完毕deque是可以用==的 
//9:12
//deque的==似乎是O(n)的
//暴力不会T掉前两个点吧 
//算了先写再说 
//9:37
//t3暴力ok
//t2暴力一会再写，先看t1，n^4的思路就是树上合并背包，直接转移
//应该是n^3的
//诶这个背包是不是还要带撤销
//别给我说洛谷给这题评个绿
//如果背包要撤销那确实是n^4的
//背包合并似乎没办法线性撤销吧
//9:51
//发现t2怎么读错题了，把s和t看反了
//何意味
//9:56
//感觉真没有什么好办法转移了。n^4就n^4吧
//9:59
//后两题不会是网络流吧，数据范围这么小
//10:01
//写t1 n^4
//10:15
//又有个思路，考虑每条边(u,v)(v是儿子)成为轻边的贡献，显然是siz[v]
//10:18
//hyw怎么输出2个0 
//哦我sz没初始化为1
//怎么输出完全错了
//看来这个思路不太行 
//hyw第一组数据pr全对 
//sz怎么乱了 
//我怎么把fa也算进sz了
//我多测怎么又没清空
//第二组数据又没对
//然后recollect2全错
//是不是哪里没开ll，define一下试试 
//好吧开不开都错 
//哦链长要+1 
//为什么+1之后第一组也wa了
//点2的重链长度为什么成3了 
//哦链长不需要+j
//ok通过了，测测recollect2
//recollect2也过了
//4怎么跑这么快还没t 
//5应该要t了
//1.304s 难道说？
//6不出意料的t了，4.451s
//感觉这个t1是可做题啊，先把t2暴力打了
//突然意识到这是省选不是NOIP，t1不一定是签，甚至不一定有签
//12代i5和至强哪个跑得快
//t2怎么放了3s，感觉就是网络流
//t1随手卡个常效果怎么这么明显，甚至过了recollector6
//难道能拿64pts
//想起我csp-s t3也是打了个暴力，考场分析复杂度分析错了，出来一看全过了（但是在uoj上hack数据T了qwq）
//能不能给这题弱一点的数据，让我a掉
//算了还是分析一下时间复杂度吧
//树形背包每次背包O(siz^2)，每个节点背包O(siz)次，一个节点O(siz^3)
//总复杂度O(Σsiz^3)<=O((Σsiz)^3)=O(n^3)
//计算答案O(n^3)
//总复杂度O(n^3)，期望40pts
//果然是复杂度分析错了
//诶来个菊花图是不是就t了
//500跑了0.9133s，看来40pts差不多稳了
//1500 t了
//目前估分：[40,64]+0+12=[52,76]
//T2是串串，只能打暴力了
//|s_1|=|s_2|且t_1≠t_2是不是也是一种摩卡串
//观察一下T3大样例的性质，一般来说这种特殊性质很奇怪的题观察大样例总有发现 
//night5全是yes是何意味
//11:05
//时间过去一半了
//估分只有52分
//T1感觉优化不了了啊
//T2还没打暴力
//T3打了暴力
//T3 checker怎么也是用的deque
//11:24
//打T2暴力
//想到一个随机化做法，正确率不知道
//先二分答案，在每次随机一个字符串
//正确率应该很低，算了打暴力吧
//11:53
//T2暴力打好了，[40,64]+15+12=[67,91]
//11:56
//第一次省选，果然还是不能至少100pts吗
//12:05
//12:16
//现在属于在卡常了，能过一个点是一个点 
//12:29
//还有一个小时
//12:31
//感觉T1可能是绿，看来我已经到了切不了绿的程度了
// 
//12:44
//T1 O(n^3)还能不能再优化
//T2 T3 观察大样例得不出什么结论啊
//省选day1大失败
//12:50
//明天来三道我会做的adhoc吧
//

//Dream
//P11831
//P14636
//P156??

//T2应该是网络流，求长度最小的字符串可能要费用流
//怎么感觉T3更像网络流呢，T2更像串串
//Counting,Construction,Construction
//这就是省选吗？
//CSP NOIP 省选

//The star

//...

//Future...

//...

//Forget me.

//13:01 
//发现自己已经在随机说话了，但是结束只有30分钟了 
//检查一下文件输入输出
//T2怎么写的string1.in，string1.out
//赶快改回来
//13:04
//“看来，旅途到此为止了呢”

//counting,construction,construcion
//ds呢
//graph呢
//numbertheory呢
//

//
//
//保存失败

//一路走过来...

//从 !noip@Nov29,2025:dream
//
//到 Win@2026SX_Day1#AK!
//
//再到 ...

//NOIP2025，我因为测试点判断写错，挂了20分
//联合省选2026......
//

//13:12
//Day1已经结束，Day2尚未到来
//进队已无希望
//我的这个赛季，就这么结束了呢...
//诶不对
//Σsiz^3不一定小于于O(n^3)，如果是树是一条链那就还是O(n^4)的 
//所以时间复杂度还是O(n^4)
//但是怎么跑的这么快，我解释不了
//撤销背包应该可以换成分治，就O(n^3 log n)了
//但是没时间了，现在是13:20
//如果直接撤销相当于做一次多项式除法
//
//13:21
//还有10分钟
//检查一下文件
