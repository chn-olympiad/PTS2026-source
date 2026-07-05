#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
const int N;
//变量就不定义了
void add(int u,int v)
{
	to[idx]=v;
	ne[idx]=h[u];
	h[u]=idx++;
}
void exgcd()
{
	//这是一个假的求逆元，演戏演全套
}
int p[]//概率
int wson;//记录重链长度
void dfs1(int u,int f)
{
	for(int i=h[u];~i;i=ne[i])
	{
		int j=to[i];
		if(j==f) continue;
		dfs1(j,u);
		//下面算概率
		//概率应该是(1-P(选择的儿子))*(wson重链长度)/总的答案
	}
}
signed main()
{
	//如果我的式子没有推错的话，下面的代码就是正解
	//但是我已经忘记怎么求逆元了
	//气笑了，只记得模数是质数，和欧拉定理有一些关系
	//明年再来吧
	//不知道会不会有迷惑行为大赏收录我
	//freopen(;
	//freopen(;
	//freopen(;	//freopen(;
		//freopen(;
			//freopen(;
				//freopen(;
					//freopen(;
	freopen();
	freopen();
	//因为反正不对，这就是一个伪代码，我开兴就好
	int c,t;
	cin>>t;
	while(t--)
	{
		//懒得清空多测了
		int n;
		cin>>n;
		for(int i=1;i<=n;i++)
		{
			int u,v;
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
	}
	for(int i=1;i<=n;i++)
		y[i]=exgcd(i);//记录逆元
	dfs1(1,1);//求概率
	for(int i=1;i<=n;i++)
	{
		for(int id=1;id<=path[i];i++)//假装这里有一个记录了路径的数组
		{
			//下面是柿子，Qi表示有Q条边为轻边的概率
			Q0=p1*p2*......*pl;
			Q1=Q0*[1*y[p1]+1*y[p2]+1*y[p3]+...+1*y[pk]-k];
			Q2=Q1*Q1*y[2]-1*y[l*l];
			Q3=Q2*Q1-2*y[L];
			......
			Qk=Q(k-1)*Q1-(k-1)*y[L];
			ans=Q0*0+Q1*1+......+QL*L;
		}
		res+=ans;
	}
	cout<<res;
	//算法复杂度为O(n^2),瓶颈在于计算每个点的期望
	//计算逆元复杂度为nlogn，但是好像有线性的方法来着？
	//这里用了类似于递推的思想，实现了O(1)转移每条边的不同取值
	//这里省略了大量细节和标准，但是代码整体思路框架就是这样
	//下辈子会记得好好复习数论的：)
	//洛谷关注lk_er喵
	//洛谷关注lk_er喵
	//洛谷关注lk_er喵
	//SXOI恐迎来大变
	return 0;
}