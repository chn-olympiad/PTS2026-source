//when you use vector or deque.jpg
//by OldDriverTree
#include"perm.h"
#include<bits/stdc++.h>
#define range(vec) vec.begin(),vec.end()
#define P pair<int,int>
#define mid (l+r>>1)
using namespace std;
const int N=3e4;
int a[N],b[N];

void init(int c,int t) {
	
}
int calc(int l,int r) {
	return min(a[r],b[l]);
}
vector<int> perm(int n)
{
	vector<int> p(n); stack<int> s;
	for (int i=0;i<n;i++) a[i]=b[i]=0;
	int l,r=n-1,val=1; b[0]=a[r]=n;
	while (r&&a[r]) r--,a[r]=query(0,r);
	if (!a[r]) r++; l=r;
	for (int i=1;i<=l;i++) b[i]=query(i,n-1);
	while (val<n)
		if (a[r]>val) {
			int cur=l; l--;
			while (calc(l,r)==val)
			s.push(l),l--; p[l]=val++;
			while (val<calc(l,r) )
			p[s.top()]=val++,s.pop();
		}
		else {
			int cur=r; r++;
			while (calc(l,r)==val)
			s.push(r),r++; p[r]=val++;
			while (val<calc(l,r) )
			p[s.top()]=val++,s.pop();
		}
	return p;
}
/*
首先要找到 0 的位置 p
然后显然只有包含 p 的询问有用  
一个区间 mex 只和他包含的最大前缀有关
我们可以先 log_3 n 查出 p
然后查 [1,p] 和 [p,n]，判断 1 在哪个区间 
假设在左边，我们每次向左移，找到 1 的位置 
令当前区间为 [l,r]，每次会把长度至少扩展 1
2n+log_3 n，能否省掉第一步判断  
我们先把所有前缀查一遍，就能做到 2n（也就是说只有 r 变化时我们才需要多查一次）
那么每次若向右扩展，则我们不需要额外的询问，若向左扩展，则需要 
这样查询次数为 n+p-1
考虑一个更为劲爆的做法，我们从后往前查前缀，若查到 [0,p-1] 为 0，那么停下来，得到 p
查询次数为 [p-1,n-1]+[1,p-1]=n
感觉我们会有很多没用的查询，比如说我们查到 p 后，如果向右扩展 x，则 x-1 个都没用  
我会做特殊性质 A,B
考虑 B，此时排列唯一
log_3 n 查出 p，每次假设当前前缀为 [l,r]
每次查 [1,r]，若不变则下一个位置为 r+1，否则为 l-1
这能扩展到一般情况吗， 感觉能？
我们能用 x 次操作使区间扩展 x 吗 
或者说有没有厉害的倍增做法  
9:23 我会 75pts 
9:36 我会 100pts 
9:43 我不会 100pts 
用 n-p+1 次操作查完 [p,n] 的前缀，p-1 次操作查完 [1,p] 的后缀 
即我们可以用 n 次操作查出所有前缀和后缀  
如何根据所有前缀和后缀得到整个排列  
[l,r] 的 mex 为 min(pre_r,suf_l) 
9:56 我会 100pts 
10:15 通过大样例 
*/
