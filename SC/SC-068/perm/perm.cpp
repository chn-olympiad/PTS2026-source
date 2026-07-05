#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

const int MAXN = 3e4+5;

struct BIT{
	int n, c[MAXN], b[MAXN];
	inline void Init(int N){
		n = N;
		for(int i = 1; i <= n; i++)	c[i] = b[i] = 0;
		return;
	}
	inline void Add(int x){
		if(b[x])	return;
		b[x] = 1;
		for(int i = x; i <= n; i += i&-i)	++c[i];
		return;
	}
	inline int Query(int x){
		int sum = 0;
		for(int i = x; i; i -= i&-i)	sum += c[i];
		return sum;
	}
	inline int Find(int x){
		int l = x, r = n, tmp = Query(x-1);
		while(l < r){
			int mid = (l+r)>>1;
			if(Query(mid)-tmp < mid-x+1) r = mid;
			else l = mid+1;
		}
		assert(!b[l]); 
		return l;
	}
} ds;

void init(int c, int t){
	return;
}

vector<int> perm(int n){
	vector<int> pre(n+5), suf(n+5), qwq(n+5, -1);
	vector<int> L(n+5), R(n+5), bjt(n+5);
	ds.Init(n);
	int idx = n;
	while(idx > 1){
		--idx;
		pre[idx] = query(0, idx-1);
		if(!pre[idx])	break;
	}
	idx += 2;
	while(idx > 2){//!
		--idx;
		suf[idx] = query(idx-1, n-1);
	}
	pre[n] = suf[1] = n;
//	for(int i = 1; i <= n; i++)	cout<<pre[i]<<" "; puts("");
//	for(int i = 1; i <= n; i++)	cout<<suf[i]<<" "; puts("");
	for(int i = 1, j = n; i <= n; i++){
		if(pre[i] == pre[i-1])	continue;
		qwq[i] = pre[i-1], bjt[qwq[i]] = 1, ds.Add(i);
		while(suf[j] < pre[i])	--j;
		L[pre[i]] = j, R[pre[i]] = i;
	}
	for(int i = n, j = 1; i >= 1; i--){
		if(suf[i] == suf[i+1])	continue;
		qwq[i] = suf[i+1], bjt[qwq[i]] = 1, ds.Add(i);
		while(pre[j] < suf[i])	++j;
		L[suf[i]] = i, R[suf[i]] = j;
	}
//	for(int i = 0; i <= n; i++)	cout<<L[i]<<" "<<R[i]<<endl;
	for(int i = 0, j = -1; i <= n; i++){
		if(!L[i])	continue;
		int idx = L[i];
		while(j < i-1){
			++j;
			if(bjt[j])	continue;
//			cout<<"*"<<idx<<" "<<j<<endl;
			idx = ds.Find(idx);
			assert(idx <= R[i]);
//			cout<<"#"<<idx<<" "<<j<<endl;
			qwq[idx] = j;
			ds.Add(idx);
		}
	}
	vector<int> ans;
	for(int i = 1; i <= n; i++)	ans.push_back(qwq[i]);
	return ans;
}

/*
兄弟们觉得我能写出来交互题吗。

好家伙是 mex，陈思宇有福了。

？这个 starmap 不是传统型吗怎么也有交互库。

T3 题懒得读了。

先不管怎么做，搞一个答案出来。

有一些猜想，但还需谨慎验证。
：正着做一次前缀询问，倒着再做一次前缀询问，我们就能得到答案。

或许我们应该先思考：如果我们手上有 n^2 次询问信息，那么怎么构造出一个合法排列。
我希腊奶。我们先试一下前面的吧。
感觉不好。最好还是先搞清楚这个，再想前面的怎么办。
先找到 0 在哪里。然后分析 1 的位置。。
以 0 为起点访问周围的区间容易做到。
然后在 0,1 之间的点就没有办法确定其相对位置顺序了。
然后找 2。只要枚举包含 0,1 的区间即可。
这样做下来似乎是 2n 的？
并非。不行。
我突然觉得似乎还是前后缀信息最有效。或许我们需要做的是更改一下得答案的方法。
是的，关键在那些“不能确定位置”的点。
还是假设 0,1 都有了那么：
1.	前后缀都有 2：说明 2 在中间。
2.	否则说明 2 在左/右。
如何更简单地刻画这个问题？
找到前后缀中相等的变化值，配对？
感觉挺对的。然后需要确定哪些值永远无法确定位置。
小于相等值，且位置不确定的，一定在中间？
仍然需要斟酌一下细节。
考虑通过配对，我们实质得到的是什么——“极小 mex 区间”。
那么更严谨的定义其实应该是：若有 mex[1,r]=a，mex[l,n]=b，a<=b
那么 [l,r] 就为 mex=a 的极小区间。
我们可以对每个确定值处理出这样的区间。可以料想到的是，它们互相包含。
按照值从小到大构造即可。

我知道现在要询问 2n 次且时间复杂度也不对。
让我们思考如何只询问 n 次。
好吧，虽然我没想到询问次数减少的方法，但我想到一个线性时间的方法。
就是不停地拐弯。这样实现起来很方便。
不对。这样其实和之前一样。我们需要给之前的方法加上链表。
链表是不佳的。需要树状数组。 
突然想到一个询问 n + log n 次的方法
相当于二分 0 的位置，然后左右只用各处理一半。
好的，现在的问题落在了如何更快地找 0 上。

一个想法是充分利用二分询问的结果。
但是，一个询问“是否有效”我们并无法预知。
啊，其实解决方法很简单。根本不用二分。
先从最远处开始处理。等到为 0 时，切换另一者。
完美解决。 

哈哈，写了一场 T1（
没事我是娱乐选手。至少写出来了，我很开心。 

it's 2026 and i have no idea what is going on in my life!
*/