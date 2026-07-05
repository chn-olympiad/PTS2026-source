#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){return;}
struct node{int l,r,ans,id;}w[100005];
int cmp1(node a,node b){return (a.r==b.r?a.l<b.l:a.r<b.r);}
int cmp2(node a,node b){return a.id<b.id;}
map<int,map<int,int> >mp,mp1;
int a[100005],fa[100005];
int find(int x){return (fa[x]==x?x:fa[x]=find(fa[x]));}
void qry(int l,int r,int n)
	{
	if(l>r||l<0||r>n-1)mp[l][r]=-1145141919;
	else if(!mp1[l][r])mp[l][r]=query(l,r),mp1[l][r]=1;
	return;	
	}
std::vector<int>perm(int n) 
	{
	mp.clear();mp1.clear();memset(a,-1,sizeof a);for(int i=0;i<n;i++)fa[i]=i;
	for(int i=0;i<n;i++)w[i].l=0,w[i].r=n-1,w[i].ans=0,w[i].id=i;
	int l=0,r=n-1,k0=0,k1=0;
	while(l<r-1)
		{
		int mid=(l+r)>>1;qry(l,mid,n);
		if(mp[l][mid])r=mid;
		else l=mid;
		}
	qry(l,l,n);
	if(mp[l][l])k0=l;
	else k0=r;
	w[0].l=w[0].r=k0;
	qry(0,k0,n);
	if(mp[0][k0]>1)
		{
		w[1].l=0,w[1].r=k0-1;
		l=w[1].l,r=w[1].r;
		while(l<r-1)
			{
			int mid=(l+r)>>1;qry(mid,k0,n);
			if(mp[mid][k0]>1)l=mid;
			else r=mid;
			}
		qry(r,k0,n);if(mp[r][k0]>1)k1=w[1].l=w[1].r=r;
		else k1=w[1].l=w[1].r=l;
		}
	else 
		{
		w[1].l=k0+1,w[1].r=n-1;
		l=w[1].l,r=w[1].r;
		while(l<r-1)
			{
			int mid=(l+r)>>1;qry(k0,mid,n);
			if(mp[k0][mid]>1)r=mid;
			else l=mid;
			}
		qry(k0,l,n);if(mp[k0][l]>1)k1=w[1].l=w[1].r=l;
		else k1=w[1].l=w[1].r=r;
		}
	//cout<<k0<<' '<<k1<<'\n';
	if(k0>k1)swap(k0,k1);
	for(int i=2;i<n;i++)
		{
		qry(k0,k1,n);
		while(mp[k0][k1]>i){w[i].l=k0+1;w[i].r=k1-1;i++;}
		if(i>=n||(k0==0&&k1==n-1))break;
		qry(0,k1,n);
		int g1=mp[0][k1];
		if(g1==i)
			{
			while(k1++)
				{
				qry(k0,k1,n);
				int g=mp[k0][k1];
				if(g>i){w[i].l=w[i].r=k1;break;}	
				}
			}
		else 
			{
			while(k0--)
				{
				qry(k0,k1,n);
				int g=mp[k0][k1];
				if(g>i){w[i].l=w[i].r=k0;break;}	
				}
			}
		}
	std::sort(w,w+n,cmp1);
	for(int i=0;i<n;i++)
		{
		for(int j=w[i].l;j<=w[i].r;j++)
			{
			j=find(j);
			if(a[j]==-1){a[j]=w[i].id;w[i].ans=j;fa[j]=find(j+1);break;}
			}
		}
	std::sort(w,w+n,cmp2);
	//for(int i=0;i<n;i++)cout<<w[i].l<<' '<<w[i].r<<' '<<w[i].ans<<'\n';
	std::vector<int>e;
	for(int i=0;i<n;i++)e.push_back(a[i]);
	return e;
	}
/*
luogu:1058570.

好的我的d1t1果然被卡了，多了个 $\log p$，大样例跑了19s。。。
没办法，考场上RE了，尽力了。
拿下 64+15+12=恭喜接广。
 
鉴于我的省选目标是100pts，我可以认为我今天能摆了。反正题目肯定很难（

d2只要不是什么 8+0+0 之类就行。

??????????????其实我觉得0+0+0未尝不可。

看来得冲T1了。妈妈我会nlogn了！
进而会了O(n)。
 
样例2 Correct104？你不是tzq，你到底是谁！！！
 
造两组大样例看看。
 
不对啊，复杂度是O(Tn^2)的。优化一下。      
 
复杂度居然是O(Tn^3)的，瓶颈在交互库。（？）
我这里也是O(Tn)了好吧。
理论查询次数 n+2 log n，实际随机数据得分接近98，预计得分[84,98]。
Your D1T1&D2T1 are just so-so.（虽然我没过，但能让我骗这么多分，弱爆了）   
 
剩下两题不想写了，就这样吧。[64,100]+15+12+[84,98]+0+0=【数据删除】。 
 
n^3交互库你是人啊，难怪跑不出来。害得我对着n=30000的手造样例看了半天。不过操作次数似乎没有30000？
太智慧了，n^2交互库我都会写。CCF也是人才济济。
 
不对，这题要不要开freopen？鉴于输入都没有，应该不用了吧，，，算了不管了。
 
这位OI低手发现自己的省选分数比CSP和NOIP都要高。qwq
好歹给我争取了来年CSP的机会，又可以多搞几个月颓了哈哈。
 
来都来了，推一下歌单吧。
Daylight,Counting stars,Something just like this,Paradise,Waiting for love之类的。
你问中文歌呢？我也不知道。lol 
*/
