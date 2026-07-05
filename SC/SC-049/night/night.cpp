/*
还剩半个小时了，已经完全没有思考能力了，估分和模拟赛一样都没有上三位数，很难想象这是一个高一的 oier。

感觉自己对竞赛的兴趣已经无法与最开始那样相比，那个时候啥也不会，但是快乐地学会一个又一个的新算法。

我也一直在问自己还喜欢竞赛吗，我不知道，我很想迫使自己认为自己还喜欢竞赛，但是实际上我不知道。但是我到底喜欢什么？看书看一会就不想看了，电影很多都是看着进度条熬得，体育运动一旦发挥不好就很难受，就算是爱玩的游戏也会很快乏味，倒不如说竞赛也是和它们一样的罢了，至少比常规好（笑）。

应该还会再打一年吧，但愿，等明年的省选我会怎么样呢？不知道啊（笑）。

还是祝每一个学长都能够进入省队吧。

还剩最后十分钟

感觉最害怕的事情不只是不会，而是自己不会而其他人都觉得很简单啊，这种想法挺有问题的。

但是如果是公认的难题，那么可能对我有一定的安慰作用吧，不然可能又要陷入自我怀疑的最差处境了。

就这样吧，祝我好运。
*/
#include<iostream>
#include<cstdio>
#include<algorithm>
#include<bitset>
#include<vector>
#include<climits>
#include<queue>
using namespace	std;
#define ll long long
#define rnt register int
#define gr getchar
#define pr putchar
#define N 500005
#define M 1000000007
inline ll read()
{
	int f=1;
	ll x=0;
	char ch=gr();
	while (ch<'0' || ch>'9') ch=='-'?f=-1,ch=gr():ch=gr();
	while (ch>='0' && ch<='9') x=(x<<3)+(x<<1)+(ch^48),ch=gr();
	return x*f;
}
int a[N],b[N];
deque<int> q;
void work()
{
	int n=read(),m=read();
	bool f;
	q.clear();
	for (rnt i=1;i<=n;i++) a[i]=read(),q.emplace_back(a[i]); 
	for (rnt i=1;i<=m;i++) b[i]=read();
	if (n==m)
	{
		f=1;
		for (rnt i=1;i<=n;i++)
			if (a[i]^b[i])
				f=0;
		if (f) return puts("Yes"),pr(10),void();
	}
	if (n<=20)
	{
		for (rnt i=0;i<1<<(n-m);i++)
		{
			f=1;
			for (rnt j=0,x,y;j<n-m;j++)
				if (i>>j&1)
					x=q.back(),q.pop_back(),y=q.back(),q.pop_back(),q.emplace_front(x^y);
			else x=q.front(),q.pop_front(),y=q.front(),q.pop_front(),q.emplace_back(x^y);	
			for (rnt i=0;i<m;i++)
				if (b[i+1]^q[i])
					f=0;
			if (f)
			{
				puts("Yes");
				for (rnt j=0;j<n-m;j++) cout<<(i>>j&1)+1<<" ";
				return pr(10),void();
			}
			q.clear();
			for (rnt i=1;i<=n;i++) q.emplace_back(a[i]);
		}
	}
	if (m==1)
	{
		int sum=0;
		for (rnt i=1;i<=n;i++) sum^=a[i];
		if (sum==b[1])
		{
			puts("Yes");
			for (rnt i=1;i<=n-1;i++) cout<<1<<" ";
			return pr(10),void();
		}
	}
	if (m==2)
	{
		int sum=0;
		for (rnt i=1;i<=n;i++) sum^=a[i];
		for (rnt i=1;i<=n;i++)
			for (rnt j=i;j<=n;j++)
			{
				int sum2=0;
				for (rnt k=i;k<=j;k++) sum2^=a[k];
				if (((sum2==b[1] && (sum^sum2)==b[2]) || (sum2==b[2] && (sum^sum2)==b[1])) && i-1!=n-j && (j-i+1)%3!=0)
				{
					puts("Yes");
					int num1=i-1,num2=n-j;
					while (num1+num2>1)
					{
						while (num2>1) cout<<2<<" ",num2-=2,num1++;
						while (num1>1) cout<<1<<" ",num1-=2,num2++;
					}
					if (num1)
					{
						num1=0,num2=j-i+1;
						while (num1+num2>1)
						{
							while (num2>1) cout<<2<<" ",num2-=2,num1++;
							while (num1>1) cout<<1<<" ",num1-=2,num2++;
						}
					}
					else
					{
						num1=j-i+1,num2=0;
						while (num1+num2>1)
						{
							while (num2>1) cout<<2<<" ",num2-=2,num1++;
							while (num1>1) cout<<1<<" ",num1-=2,num2++;
						}
					}
					return pr(10),void();
				}
			}
		
	}
	puts("No");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),t=read();
	while (t--) work();
	return 0;
}