#include "starmap.h"
#include <bits/stdc++.h>
#define N 520
using namespace std;

void init(int c, int t) {
    return;
}

int a[N][N];

void clear(){
	for(int i=1;i<=500;i++)
		for(int j=1;j<=500;j++)
			a[i][j]=0;
	return ;
}
void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v) {
	int ans=m;
	for(int i=0;i<m;i++)
		a[u[i]][v[i]]=a[v[i]][u[i]]=1;
	vector<vector<int> >s;
	if(k==3){
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(a[i][j])continue;
				for(int k=1;k<=n;k++){
					if(k==i||k==j)continue;
					if(a[i][k]||a[j][k])continue;
					vector<int>p(3);
					p[0]=i,p[1]=j,p[2]=k;
					s.push_back(p);
					a[i][j]=a[j][i]=a[i][k]=a[k][i]=a[j][k]=a[k][j]=1;
					ans+=3;
					break;
				}
			}
		}
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!a[i][j])continue;
				for(int k=1;k<=n;k++){
					if(k==i||k==j)continue;
					if(a[i][k]||a[j][k])continue;
					vector<int>p(3);
					p[0]=i,p[1]=j,p[2]=k;
					s.push_back(p);
					a[i][k]=a[k][i]=a[j][k]=a[k][j]=1;
					if(a[i][j])ans++,a[i][j]=a[j][i]=0;
					else ans+=3,a[i][j]=a[j][i]=1;
				}
			}
		}
	}
    report(ans);
    for(auto now:s)
    	invert(now);
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static 
/*
## T2



$\text{T2}$ 就是给一个图，每次操作选取 $k$ 个不同的点，使这些点之间边状态反转，求至多 $p$ 次操作之后最多有多少边。

感觉很困难啊。

我们大胆提出猜测，这个 $p$ 只是为了限制我们的构造，事实上这个 $p\ge \frac{n(n-1)}{2}$ 已经可以保证答案最大了。

首先我们考虑第一问：这个最大值怎么求。

额，我们考虑进行无数次情况，最后稳态的时候肯定是对于任意 $k$ 个点他们之间的边都大于等于 $\frac{k(k-1)}{4}$。但是这个稳态有很多，~~模拟退火！~~

感觉还是很困难。

这个猜测好像很显然（）

查看特殊性质 $k=3$ 的情况。

...不会

我怎么连暴力都写不出来啊我怎么连暴力都写不出来啊。

失败了失败了失败了

刚刚把 $\text{T1}$ 补出来了，切了。感觉也就这个题能得分了，试一下。

草了，一点不会。

你不能真让我跑退火吧你不能真让我跑退火吧你不能真让我跑退火吧

事已至此，先吃个奥利奥

我不能 $100+0+0$ 吧，我不能 $100+0+0$ 吧

感觉大众分 $120$ 我死定了我死定了我死定了

一共有 $124750$ 条边

?想了 $inf$ 分钟，真的没法啊...$k=3$ 也不会写，现在是 13:10，没有任何办法。

再享受一下，OI 生涯的最后 20 min，奥，现在是 18 min 了。

回去之后怎么办呢？现在同学们大概已经放学了吧，都开始紧张地在准备一模了吧，唉，省选和一模冲突了，没招啊。

时间是个神奇的东西，说它快吧，很难想象追忆到现在才一年；说它慢吧，却还有一年零不到九十天就要高考了。

回忆去年我 Day 2 在干什么呢？嗯...应该在反复看着追忆，暗暗神伤吧。

即将退役，心里倒是比我曾想过的那般平静。

我做不到。

真的 $100+0+0$ 了呢。

不知道我日后再看到这句话会是什么心情，会不会埋怨现在的我没有再拼一拼。

或许吧。

再见，再不见。

下一次就是 ACM 了。我应该会选择信息类专业吧，应该。

倒是可以放松一点了，我好累啊。

还有，最后的十分钟。

不想写东西了，让我静静思考一会吧。

延迟时间了，我的 OI 生涯又多了 15 min。 

要是日后发现真有人退火草过去了 
*/
