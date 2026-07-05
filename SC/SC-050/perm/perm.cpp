#include<bits/stdc++.h>
#include "perm.h"
#define pb push_back
#define eb emplace_back
#define pii pair<int,int>
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define Rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=3e4+10;

void init(int c, int t) {
	return;
}
std::vector<int> perm(int n) {
	static int a[N],b[N],pos[N];
	rep(i,0,n-1) a[i]=query(0,i),pos[i]=-1;
	rep(i,0,n-1) b[i]=query(i,n-1);
	vector<int> ans(n,-1);
	rep(i,1,n-1) if (a[i]!=a[i-1]) ans[i]=a[i-1],pos[ans[i]]=i;
	Rep(i,n-2,0) if (b[i]!=b[i+1]) ans[i]=b[i+1],pos[ans[i]]=i;
	vector<int> no;
	rep(i,0,n-1) if (ans[i]==-1) no.eb(i);
	int L=pos[0],R=pos[0];
	rep(i,1,n-1) {
		if (pos[i]==-1) {
			auto it=lower_bound(no.begin(),no.end(),L);
			pos[i]=(*it),ans[(*it)]=i;
			no.erase(it);
		} else L=min(L,pos[i]),R=max(R,pos[i]);
	}
	return ans;
}
/*
哎嘻嘻，你怎么知道我前天晚上才看过这个结论

对于排列的 mex : mex(l,r) = min( mex(1,r) , mex(l,n) )

首先需要明白一个事情，什么时候有多组答案？

0 2 3 1

0 3 2 1

本质相同，也就是说，对于一个数 x，我只关心 x+1 的位置

若 x+1 在 [0,x] 的区间中，那么就是随便放的。

首先有一个很显然的 2n 次数的做法嘛，你直接前缀扫一遍，后缀扫一遍，即可求出答案

那么现在考虑一下怎么优化？

我去我 tm 不知道怎么优化。。。。。。。。。。。。
*/