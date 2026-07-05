#include "perm.h"
#include<bits/stdc++.h>

#define i64 long long
#define i128 __int128
using namespace std;
map<pair<int,int>,int >M;

int Query(int l,int r){
	if(l>r)return 0;
	if(M[{l,r}])return M[{l,r}];
	return M[{l,r}]=query(l,r);
}

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vector<int>a(n);
    queue<int>q;
    if(n==1){a[0]=0;return a;}
    int L=0,R=n-1,las,ll=Query(1,n-1),rr=Query(0,n-2);
    a[0]=ll;a[n-1]=rr;
	for(int i=max(ll,rr)+1;i<n;i++)
		q.push(i);
	las=max(ll,rr);
    while(L+1<R){
    	if(ll>rr){//从左边 
    		L++;
			int now=Query(L+1,R);
			if(now==ll)
				a[L]=q.front(),q.pop();
			else a[L]=now,ll=now;
		}
		else {
			R--;
			int now=Query(L,R-1);
			if(now==rr)
				a[R]=q.front(),q.pop();
			else a[R]=now,rr=now;
		}
		for(int i=max(ll,rr)+1;i<las;i++)
			q.push(i);
		las=max(ll,rr);
	}
	M.clear();
	return a;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
/*
## T1

OK，我们看到 $\text{T1}$，就是说根据交互给出任意一种排列就可。

交互给出区间 $\text{mex}$，对于这个东西我们应该先找到 $0$ 的位置，然后呢？

找到 $0$ 的位置，这个位置一定是唯一确定的。我们思考一下 $1$ 的位置能否唯一确定。

显然是可以的，我们先确定是在 $0$ 的左边还是右边，然后我们如果一个一个找显然是可以找到的，

我们实际操作的时候可以二分的去找，找 $0$ 和 $1$ 一共是 $2\log_2 n$ 次操作。

接下来我们询问必须包括 $0-1$ 这个区间，这个 $0-1$ 之间的顺序显然我们已经无法得到，

我们思考如果对于剩下的区间一个一个询问能得到什么东西

首先就是恰好是 $0-1$ 这个区间，如果结果不是 $2$ 的话，里面一些数字我们显然已经可以确定。

等下，如果结果是 $2$ 的话，我们好像可以唯一确定 $2$ 的位置...

同理我们肯定能找到第一个外面的数字——即外面最小的数字。

我们假定是 $x$ 如果我们确定了 $0,1,x$ 三个数字的位置，然后呢？

额，好像，这个区间我们就相当于是扩大了，对于里面的数字我们又可以进行确定一部分。

那么我们一直这样下去的话，貌似询问上限应该是 $n \log n$，其中细节要处理一下，我们可以安装区间顺序存储下里面的下标。嗯，应该是对的。写一下试试。

OK，写完了，我们尝试优化这个算法

...不是，这怎么优化成 $n$ 次的，看起来就很不可做吧。

光找 $0$ 就是一个  $\log$ 了，这对吗。

这个算法在随机排列下具有良好的速度，但是特殊性质 B 就给我卡死了啊。

这个极端情况直接卡到 387272 了啊

哭

基本差不多就是 0.3 啊

哭，呜呜呜

特殊性质 B 应该是关键突破口，考虑一下

我好像找到一个 $2n$ 的做法

嗯，就比 $2n$ 多一点点，很可以，

就是我们二分的时候  $\text{query} (0,mid)$ 而不是 $(l,mid)$ ，从右同理，这样的话我们询问次数就可以控制在 $2n$ 附近。

计算一下得分

嗯，应该是 $70$ 分，改一下格式，先跑路。打打骗分。

欸嘿，我好像又会了 B 的 $5$ 分。

踏马的 $5$ 分还打吗。

踏马的 $\text{T2,T3}$ 怎么一点分都拿不到啊。

思考一下，其实还能进一步优化，对于 $0-x$ 区间的查询，如果结果不是 $0$ 的话，那么 $x+1,n-1$ 这个区间必定是 $0$ 。

稍微搞一下看看能跑多少。

不对啊，搞啥搞。我二分的时候把剩余情况全排除了啊。踏马的。

那如果结果是 $0$ 的话怎么搞呢。

踏马的结果是 $0$ 只能说明 $0$ 不在这一段，我二分的  $0$ 啊。

等等等等...

我们进行一点小优化，首先 $0$ 和 $n-1$ 处的数必定能唯一确定。

嗯...有啥用呢（） 卡一下试试吧。

喜报：卡了跟没卡似的（）

口胡一下 B

这个就是反过来，找最大值——反正就在两头。

但是这玩意不能拓展到正解。

因为如果把 $n-1$ 放在 $0-1$ 中间，哎等下，如果我们找到了两头的...设其中较小值为 $w$,那么比 $w$ 大的数我们就可以随便放了。

那么这个 $w$ 是不是最大的我们已经不在乎了。他就可以当最大值用。

从最大值那里往回找，如果这个值改变了，那这个值就确定了，否则我们可以随便填一个数。

如果 $min$ 改变了直接改变查询方向就可以。卧槽！

卧槽！卧槽！卧槽！卧槽！卧槽！卧槽！卧槽！卧槽！

为啥 WA 了。

细节小问题

切了。

就这样，over。
*/ 
/*
老代码：
#include "perm.h"
#include<bits/stdc++.h>

#define i64 long long
#define i128 __int128
using namespace std;
map<pair<int,int>,int >M;

int Query(int l,int r){
	if(M[{l,r}])return M[{l,r}];
	return M[{l,r}]=query(l,r);
}
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    vector<int>a(n);
    queue<int>q;
    if(n==1){a[0]=0;return a;}
    a[0]=Query(1,n-1);
    a[n-1]=Query(0,n-2);
	int i_0,i_1;
	int l=0,r=n-1;
	if(a[0]==0)l=r=0;
	if(a[n-1]==0)l=r=n-1;
	while(l!=r){
		int mid=l+r>>1;
		if(Query(0,mid)==0)l=mid+1;
		else r=mid;
	}
	i_0=l;
	if(a[0]==1){i_1=0;goto rp;}
	if(a[n-1]==1){i_1=n-1;goto rp;}
	if(Query(0,i_0)==1){
		//左边没有 1 ，1 在右边 
		l=i_0+1,r=n-1;
		while(l<=r){
			int mid=l+r>>1;
			if(Query(0,mid)==1)l=mid+1;
			else i_1=mid,r=mid-1;
		}
	}
	else {
		//1在左边 
		l=0,r=i_0-1;
		while(l<=r){
			int mid=l+r>>1;
			if(Query(mid,n-1)==1)r=mid-1;
			else i_1=mid,l=mid+1;
		}
	}
	rp:;
	l=i_0,r=i_1;a[i_0]=0;a[i_1]=1;
	if(l>r)swap(l,r);
	for(int i=l+1;i<r;i++)
		q.push(i);
	int now=Query(l,r);
	for(int i=2;i<now;i++)
		a[q.front()]=i,q.pop();
		
	while(l!=0||r!=n-1){
		if(a[0]==now){
			int x=0;
			for(int i=x+1;i<l;i++)
				q.push(i);
			l=x;
			int nex=Query(l,r);
			for(int i=now+1;i<nex;i++)
				a[q.front()]=i,q.pop();
			now=nex;
			continue;
		}
		if(a[n-1]==now){
			int x=n-1;
			for(int i=r+1;i<x;i++)
				q.push(i);
			r=x;
			int nex=Query(l,r);
			for(int i=now+1;i<nex;i++)
				a[q.front()]=i,q.pop();
			now=nex;
			continue;
		}
		int qu=Query(0,r),x=-1;
		//找 now
		if(qu==now){//下一个要找的在右边 
			int L=r+1,R=n-1;
			while(L<=R){
				int mid=L+R>>1;
				if(Query(0,mid)==now)L=mid+1;
				else x=mid,R=mid-1;
			}
			a[x]=now; 
			for(int i=r+1;i<x;i++)
				q.push(i);
			r=x;
			int nex=Query(l,r);
			for(int i=now+1;i<nex;i++)
				a[q.front()]=i,q.pop();
			now=nex;
		}
		else {
			int L=0,R=l-1;
			while(L<=R){
				int mid=L+R>>1;
				if(Query(mid,n-1)==now)R=mid-1;
				else x=mid,L=mid+1;
			}
			a[x]=now;
			for(int i=x+1;i<l;i++)
				q.push(i);
			l=x;
			int nex=Query(l,r);
			for(int i=now+1;i<nex;i++)
				a[q.front()]=i,q.pop();
			now=nex;
		}
	}
	M.clear();
	return a;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
 
*/
