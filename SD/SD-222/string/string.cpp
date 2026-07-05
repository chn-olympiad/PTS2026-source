#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;string s;
void solve1()
{
	int p=0;
	for(int i=0;i<n;i++)p|=((s[i]-'0')<<i);
	for(int m=1;m<=15;m++)
	{
		for(int i=0;i<(1<<m);i++)
		{
			int f=0,r=0;
			for(int j=0;j<=m-n;j++)if(((i>>j)&((1<<n)-1))==p)f=1;
			if(!f)continue;
			for(int j=0;j<m;j++)
			{
				for(int k=j;k<m;k++)
				{
					if(f&&(k-j+1>s.size()||((i>>k)&1)>s[k-j]-'0'))break;
					if(f&&k-j+1==s.size()&&((i>>k)&1)==s[k-j]-'0')break;
					if(((i>>k)&1)<s[k-j]-'0')f=0;r++;
				}
				f=1;
			}
			if(r==k)
			{
				for(int j=0;j<m;j++)cout<<((i>>j)&1);
				cout<<'\n';return;
			}
		}
	}
	cout<<"Impossible\n";
}
void solve2()
{
	int m=n*(n+1)/2-1;
	if(k<m){cout<<"Impossible\n";return;}
	for(int i=0;i<n;i++)cout<<0;k-=m;
	for(;k>n-2;){k-=n-1;cout<<0;}
	for(;k;)
	{
		cout<<1;
		for(int i=1;i<n;i++)
		{
			if(k<i)break;
			k-=i;cout<<0;
		}
		if(!k)break;
		for(;k>n-2;){k-=n-1;cout<<0;}
	}
	cout<<'\n';
}
void solve3()
{
	for(int i=n;;i++)
	{
		if(i*(i+1)/2-1>k){cout<<"Impossible";break;}
		if(i*(i+1)/2-1==k){for(int j=1;j<=i;j++)cout<<(j>i-n);break;}
	}
	cout<<'\n';
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>s;
		if(c<4)solve1();
		else if(c<7)solve2();
		else solve3();
	}
}
/*
我曾经将誓言 都奉为圭臬
时间随意的踩过 只留不屑
将最初的心愿 重复一千遍
换来一万种可笑的误解
允许我将主角辞演
太呕心沥血只会变成绝世丑角
我放飞一只破茧新生的蝴蝶
不在意她会在哪里蜕变

庄周晓梦 她对我的幻象投射
她非鱼亦非我 安知我苦与乐
我是她具现的悲痛 浸满恨与自责
亦是她捏造的美梦 对爱苍白描摹
我是她试图锚定的那种可能
顾影自怜的避难所 或向死而生的象征

突破第四面墙的制约
无需再怀念断壁残垣
爬出弱小的深渊
足以使乌合之众胆怯
告别或是全新的起点
全在他者的一念之间
自救者无需折返
施以多余慰藉

曾经祈祷我有一颗镜像的心脏
如果像她们般闪耀 真实的困苦或能得以抵消
而我怀揣着残缺也能被接纳 的希望
却在唾手可得时落荒而逃
我不再奢求一个标准的回答
奢求世界沉睡童话 奢求一厢情愿的至死靡他
而我朝圣过 倒毁了的象牙塔
将如白鸟般振翅 四海为家

真正的第一首歌 诞生时就死了
骗自己我不在乎了 离开时才舍得
是的我 在没有汹涌的质朴的张扬的深爱想要言说
那些因为崇拜 才生出的如果
不要了又如何

这是我最后一次向世界告别
解开被暂停的时间
所有滤镜和魔法消失不见
让我再看着定格的默片一遍 就一遍
然后郑重向遗迹说再见

摘下微观戏剧的牌匾 向亲朋好友观众告别
承认弱小的存在 并不足以使理想瓦解
无论再见或再也不见 我们的心声已然遇见
比十年更早之前 我便歌颂着明天 
——《十重告别》 
*/ 
