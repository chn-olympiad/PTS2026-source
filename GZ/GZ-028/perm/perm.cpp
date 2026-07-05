#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

#define x first
#define y second
#define mp make_pair
#define upb upper_bound
#define lowb lower_bound
#define gmx(a,b) (a=max(a,b))
#define gmn(a,b) (a=min(a,b))
#define siz(x) ((int)x.size())
#define fil(a,x) memset(a,x,sizeof(a))
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)

/*
考虑，你先找到 0，然后下一步是找到 1，比如他们是 [p0,p1]
那么此时，l>p1, r>=p0 的所有区间都是 1
哦一个简单的 2n 做法就是问一遍 1,i 问一遍 i,n
哦事实上一个简单的做法是
如果我可以找到 0 的位置 [p,p]
那我问一下 [1,p], [p,n]
找到其中小的那一个，那么 1 就在另一边，如果 [p,n] 小
那我就问 [p-1,n], ... [l,n] 的时候，如果突然增大了，那意味着 a[l]=1
此时扩展到 [l,p]，我们问 [1,p], [l,n] 就可以得到下一个数在哪
注意到 [1,p] 问过了，[l,n] 问过了，所以不需要额外的代价，我们就可以继续缩小
能不能在找 0 的过程中，让这些区间的答案可以复用
嘛，其实你发现我们作的事情就是，找到 a[p]=0，问 i<=p, [i,n], i>=p, [1,i]
所以我们从 [1,n] 开始缩小即可
*/

typedef long long LL;
typedef unsigned long long ull;
typedef pair<int,int> PII;
typedef vector<int> VI;
typedef set<int>::iterator iter;

map<PII,int> res,st;
int qry(int l,int r) {
	if(l>r) return -1;
	if(st[mp(l,r)]) return res[mp(l,r)];
	st[mp(l,r)]=1;
	return res[mp(l,r)]=query(l,r);
}
void init(int c, int t) {
    return;
}
VI ans; set<int> pos;
void mdf(int x,int v) {
	pos.erase(x),ans[x]=v;
}
void cov(int l,int r,int u,int v) {
	if(u>v) return ;
	for(iter it=pos.lowb(l);u<=v;u++) 
		ans[*it]=u,it=pos.erase(it);
}
std::vector<int> perm(int n) {
	if(n==2) {
		if(qry(0,0)>0) return VI{0,1};
		return VI{1,0};
	}
	res.clear(),st.clear(),st[mp(0,n-1)]=1,res[mp(0,n-1)]=n;
	int p=n-1;
	while(qry(0,p)>0) p--;
	++p,res[mp(p,p)]=1,st[mp(p,p)]=1;

	ans.resize(n),pos.clear();
	for(int &x:ans) x=0;
	rep(i,0,n-1) pos.emplace(i);
	mdf(p,0);
	for(int l=p,r=p,cur=0;cur<n-1;) {
		int x=qry(l,n-1),y=qry(0,r),t=min(x,y)-1;
		if(cur<t) {
			++cur;
			if(pos.count(l)) mdf(l,cur);
			else mdf(r,cur);
			cov(l,r,cur+1,t),cur=t;
		}
		if(x<y) l--;
		else r++;
	}

    return ans;
}