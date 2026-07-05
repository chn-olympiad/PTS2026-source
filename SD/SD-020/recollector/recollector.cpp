#include<bits/stdc++.h>
using namespace std;
namespace lkwbian{
	using ll=long long;
	const int mod=998244353;
	inline ll qpow(ll x,int k=mod-2){
		ll ans=1;
		while(k){
			if(k&1)ans=ans*x%mod;
			x=x*x%mod;
			k>>=1;
		}
		return ans;
	}
	void Main(){
//		freopen("recollector.in","r",stdin);
//		freopen("recollector.out","w",stdout);
		cin.tie(nullptr)->sync_with_stdio(0);
//		cout<<277ll*qpow(20)%mod;
//		cout<<549034400ll*20%mod;
	}
}
signed main(){
	lkwbian::Main();
	return 0;
}
// Win@2026SX_Day1#AK!
/*

开考，看 A。
怎么又是 re 家族的，recall，replace，recollector，re 家族再添一员猛将[庆祝]。 
肯定要把贡献拆到边上
算概率
似乎有一个简单的 O(n^3) 暴力，虽说 tn^3 6e8+，但显然跑不满，不过才 40pts，有点蠢了，懒得写了，再想想如何优化
想法：整体算所有边 | 优化算的过程 | 减少状态量 
性质 B 也能类似地做， 48pts，没有往下的任何 idea 了。 
树形背包？ 
长链剖分？
怎么优化，都有 n^3 的地方，没招了，48pts，算了。
这道题绝对会火。

看 B。
也就会爆搜啊，15pts。
注意到复杂度一定与 k 有关。
o，B性质还有 15pts。一定是被 1 分割的若干个全 0 段。 
(k-1)(k+2x+2-2k)/2 

看 C。
这 tm 是啥？ 

夜空（night）中最亮的 string，全部都小心地收集（recollect）。 

睡了 2+5+25+21+10=63 mins 
但是感觉一直在梦游 / 但是也没多少时间清醒。 

怎么变成 -std=gnu++14 -O2 -static 了，cpu 也变了。 

随机说话： 
某个图形（不一定规则，不一定凸，感觉在格点上很有意思），用 x 条直线包围它，直线围成的面积最小 

好幽默啊，想笑。 

也是在最后一场中第一次保龄了。 
*/
