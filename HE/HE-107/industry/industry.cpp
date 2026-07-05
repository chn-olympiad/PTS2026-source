#include <bits/stdc++.h>
using namespace std;

const int M = 1e5 + 10;
struct node {
	int l, r;
	int sum, tag;
} st[M << 2];
int n, a[M], q;

void pushdown(int pos) {
	if (!st[pos].tag) return ;
	st[pos * 2].tag += st[pos].tag; st[pos * 2 + 1].tag += st[pos].tag;
	st[pos * 2].sum += (st[pos * 2].r - st[pos * 2].l + 1) * st[pos].tag;
	st[pos * 2 + 1].sum += (st[pos * 2 + 1].r - st[pos * 2 + 1].l + 1) * st[pos].tag;
}

void pushup(int pos) {
	st[pos].sum = st[pos * 2].sum + st[pos * 2 + 1].sum;
}

void build(int pos, int l, int r) {
	st[pos].l = l, st[pos].r = r;
	if (l == r) {
		st[pos].sum = a[r];
		return ;
	}
	int mid = (l + r) >> 1;
	build(pos * 2, l, mid); build(pos * 2 + 1, mid + 1, r);
	pushup(pos);
} 

void modify(int pos, int L, int R, int v) {
	if (L <= st[pos].l && st[pos].r <= R) {
		st[pos].tag += v;
		st[pos].sum += (st[pos].r - st[pos].l + 1) * v;
		return ;
	}
	int mid = (st[pos].l + st[pos].r) >> 1;
	pushdown(pos);
	if (L <= mid) modify(pos * 2, L, R, v);
	if (R > mid)  modify(pos * 2 + 1, L, R, v);
	pushup(pos);
}

int query(int pos, int L, int R) {
	if (L <= st[pos].l && st[pos].r <= R) return st[pos].sum;
	pushdown(pos);
	int mid = (st[pos].l + st[pos].r) >> 1, res = 0;
	if (L <= mid) res += query(pos * 2, L, R);
	if (R > mid) res += query(pos * 2 + 1, L, R);
	return res;
}

void change(int pos, int x, int v) {
	if (st[pos].l == st[pos].r) {
		st[pos].sum += v;
		return ;
	}
	pushdown(pos);
	int mid = (st[pos].l + st[pos].r) >> 1;
	if (x <= mid) change(pos * 2, x, v);
	else change(pos * 2 + 1, x, v);
	pushup(pos);
}

int ask(int pos, int x) {
	if (st[pos].l == st[pos].r) return st[pos].sum;
	int mid = (st[pos].l + st[pos].r) >> 1;
	if (x <= mid) return ask(pos * 2, x);
	else return ask(pos * 2 + 1, x);
}

int main() {
	
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	cin >> n >> q;
	for (int i = 1; i <= n; i ++) {
		cin >> a[i];
	}
	build(1, 1, n);
	while (q --) {
		int opt;
		cin >> opt;
		if (opt == 1) {
			int l, r, v; cin >> l >> r >> v;
			modify(1, l, r, v);
		} else if (opt == 2) {
			int l, r; cin >> l >> r;
			cout << query(1, l, r) << "\n";
		} else if (opt == 3) {
			int x, v; cin >> x >> v;
			change(1, x, v);
		} else {
			int x; cin >> x;
			cout << ask(1, x) << "\n";
		} 
	}
	
	return 0;
}

/*
开题。
怎么T1是个交互？
哎，T2怎么也是个交互？为啥开头写的是传统？
小问题，看T1
感觉0的位置很重要，那就直接二分一下0的位置？
询问次数是 logn 的
然后就傻了
感觉标准询问次数应该是n
通过观察可得，我们只需要关注跨过 0 的区间即可
然后随便画了画图，发现有一些规律？
然后就会了 n + logn 的做法。
感觉可以得到80+eps分数？
仔细看了看特殊性质，发现 n + logn 可以做到 85 分！
然后就又傻了
仔细想了不知多长时间，突然发现 0 的位置我们可以套出来！
每次我们查询 (0, i - 1)（ i 倒叙），第一次出现 0 那么就说明 p[i] = 0，这样不仅可以省掉 log n 次查询，还可以提前算出 pos0~n-1 这些位置的范围。
然后就会了
哎，这个题目下发的交互库怎么用？
算了，改成标准输入输出然后再写个check函数吧
看T2。
这是个啥？
算了，写暴力吧。
然后口胡了一个假的暴力。
哎怎么第二个样例过不去？
完了，假的要死
然后就只会8分暴力。
算了，看T3
这又是个啥？题目都看不懂
算了，写个线段树吧
写了103行，突然通知延时15min？
罚坐+写游记 
*/
