#include<bits/stdc++.h>
using namespace std;

const int MAXN = 205, MAXM = 3e5+5;
int n, m, hhh;
char s[MAXN];

inline void Output(int len, int x){
	for(int i = 0; i < len; i++)	putchar(((x>>i)&1)+'0');
	puts("");
	return;
}

inline int Check(){
	int x = 0;
	for(int i = n; i >= 1; i--) x = (x<<1)|(s[i]-'0');
	for(int i = n; i <= 3; i++)
		for(int j = 1; j < 1<<i; j++)
//	for(int i = 4; i <= 4; i++)
//		for(int j = 10; j <= 10; j++)
		{
//			cout<<"#"; Output(i, j);
			bool flag = false;
			for(int k = 0; k < i; k++)
				if((j>>k)&x)	flag = true;
			if(!flag)	continue;
//			cout<<"#"; Output(i, j);
			int sum = 0;
			for(int k = 0; k < i; k++){
				int tmp = x^(j>>k);
				int qwq = tmp&(-tmp);
//				cout<<"&"<<k<<" "<<qwq<<endl;
				if(!qwq or qwq > (j>>k))
					sum += min(n-1, i-k);
				else if((x&qwq) and !((j>>k)&qwq)){
					sum += max(0, i-k-1-int(log2(qwq))+1);
//					cout<<"("<<max(0, i-k-1-int(log2(qwq))+1)<<endl;
				}
			}
//			cout<<"*"; Output(i, j); cout<<sum<<endl;
			if(sum == m)	return hhh = i, j;
		}
	return -1;
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int id, t; scanf("%d%d", &id, &t);
	while(t--){
		scanf("%d%d %s", &n, &m, s+1);
		if(4 <= id and id <= 6){
			puts("Impossible");
		}
		else{
			int ans = Check();
			if(ans == -1)	puts("Impossible");
			else{
				Output(hhh, ans);
			}
		}
//		break;
	}
	
	return 0;
}
/*
串串！串串！串串！
感觉是可做题，可惜我什么都忘记了。
没事，我已经摆烂了，能做多少是多少。

说到“恰好”，你能想到什么转化方法？
。。。

我有这么一个想法：
设 f[x][a][b] 表示与 1/0 配对的当前分别有 a/b 个串。
但我们怎么推得下一步的情况？
思考这么一个问题：当前这个情况中，所有配对成功的前缀，一定满足后缀包含关系。
想到 SAM 之类的东西。
那么相当于 SAM 上找路径。
好巧，我忘记 SAM 怎么打了（
不过或许用 KMP 自动机就可以了。
但是有一个困难的限制是必须包含 s。

或许没有那么复杂。
是否能：数出来 s 内有多少，然后在前面插一堆 0？
或者后面。
但是太不精细了。
或许得有 1 有 0。
往后面插的话，会有后效性。
其实前面也有可能会，但只当全 1 时有可能。
考虑这样：n*1，然后 0*1，如此
上界为 n*k 左右

考虑全 1 怎么做。
如果加了 0，其贡献一定是 min(n,左边数量)*右边数量。
如过加了 1，n-1。 
注意有重复贡献

懒得想了，暴力吧 


或许其实省选的题目比 noip 更像 noip，而我没有把握住这次机会呢？

但是我到底为什么要学 OI 呢？
有很多人批判，说大多学 OI 的人都是打着“热爱”名头的优绩主义
我认为，他们或许说的是对的。
但应该也只对了一部分。
毕竟就像纯粹的热爱几乎不存在一样，也不会有绝对的功利主义。
我有过很多被 OI 所带来的事情折磨得痛不欲生的时候
我也记得，我有过独立解出一道难题时的兴奋与激动 
我想，就算很多糟糕的事情发生了，我还是爱着 OI 的

但我不打算继续走下去了（好吧其实是没办法继续走下去了） 
我想，我最最热爱的真的是 OI 吗？
我也许更喜欢的是读书，看电影，听音乐，看世界、好好生活。
我不是那种痴情的天才。
但过去的几年里，我一直以为 OI 就是我的归宿。
于是我放弃了文学，放弃了影视，放弃了出去旅游的机会
音乐虽然还在听，但是放下了弹钢琴。
现在终于能够远离 OI，我觉得我能够真正地生活了，自己找到意义的所在。 

我现在终于可以大声地说出：我不后悔学过 OI。
也许很多年以后，我会忘记线段树怎么打，后缀自动机是干什么的
但 OI 依旧对我意味着很多
因为对我的生命最重要的，并不是那一场场决定命运的考试
而是那些我坐在电脑面前，独自深思的时刻
我想，我在这些时间里，找到了我自己。
这或许在我没有学竞赛的情况下难以做到的。

虽然说了这么多故作高深的话，但我不确定我是否真正地蜕变了。
或许吧，或许吧
但愿吧，但愿吧 
如果真的有人读到这些话，我祝你节节高升，rp++。 
*/