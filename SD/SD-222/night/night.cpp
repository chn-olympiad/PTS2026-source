#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[252],b[252];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		int r=0,p=0;
		for(int i=1;i<=n;i++)r^=a[i];
		for(int i=1;i<=m;i++)p^=b[i];
		if(r!=p)cout<<"No\n";
		else
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<"1 ";
			cout<<'\n';
		}
	}
}
/*
这里是 @adorablE_buttErfly
游记部分：
8:52 大概 T1 会了一个 O(n^3) 的东西，感觉很没前途啊
10:05 T1 不会进一步的分数了，先写写吧
10:37 写完，挂飞了
10:49 有点假，写个 2^n 凑合凑合吧
10:58 我草我 2^n 咋也挂了
11:06 2^n 写完了，感觉这个时间点很没救啊，看看 T2
11:22 T2 会了个 45
11:58 写完了
12:19 T3 不会 >12，于是开始写 12
12:29 我草怎么 1~2 多测是 1000？现在只会 4 了。 
13:05 感觉一分都想不出来了，D1 得分两位数，搞笑，希望 D2 能良心点 
*/ 
