// luogu uid 1023865
#include <algorithm>
#include <cassert>
#include <iomanip>
#include <iostream>
#include <vector>
#include "perm.h"

using namespace std;

namespace xuezy {
	using pii = pair<int, int>;

	struct Network {
		static constexpr int N = 4 * 30000 + 3 + 10, M = 2 * 10 * 30000 + 10, inf = 30000;
		int n, s, t, lim, h[N], eu[M], ev[M], ew[M], ne[M], idx, cur[N], dep[N], maxflow;
		
		void init(int _n) {
			n = _n, idx = 1, maxflow = 0;
			for (int i = 1; i <= n; i++) h[i] = 0;
		}
		
		void _addedge(int u, int v, int w) {
			++idx, eu[idx] = u, ev[idx] = v, ew[idx] = w, ne[idx] = h[u], h[u] = idx;
		}
		
		int addedge(int u, int v, int w) {
//			{
//				int t = u, n = 10;
//				if (t <= n) cout << setw(10) << ("POS(" + to_string(t) + ")");
//				else if (t <= 2 * n) cout << setw(10) << ("VAL(" + to_string(t - n - 1) + ")");
//				else if (t <= 3 * n) cout << setw(10) << ("PRE(" + to_string(t - 2 * n) + ")");
//				else if (t <= 4 * n) cout << setw(10) << ("SUR(" + to_string(t - 3 * n) + ")");
//				else if (t == 4 * n + 1) cout << setw(10) << "O";
//				else if (t == 4 * n + 2) cout << setw(10) << "S";
//				else cout << setw(10) << "T";
//			}
//			{
//				int t = v, n = 10;
//				if (t <= n) cout << setw(10) << ("POS(" + to_string(t) + ")");
//				else if (t <= 2 * n) cout << setw(10) << ("VAL(" + to_string(t - n - 1) + ")");
//				else if (t <= 3 * n) cout << setw(10) << ("PRE(" + to_string(t - 2 * n) + ")");
//				else if (t <= 4 * n) cout << setw(10) << ("SUR(" + to_string(t - 3 * n) + ")");
//				else if (t == 4 * n + 1) cout << setw(10) << "O";
//				else if (t == 4 * n + 2) cout << setw(10) << "S";
//				else cout << setw(10) << "T";
//			}
//			cout << setw(10) << w << endl;
			_addedge(u, v, w), _addedge(v, u, 0);
			return idx;
		}
		
		bool bfs() {
			static int q[N], head, tail;
			head = tail = 0;
			for (int i = 1; i <= n; i++) dep[i] = 0;
			dep[q[tail++] = s] = 1;
			while (head < tail) {
				int u = q[head++];
				for (int i = h[u]; i; i = ne[i])
					if (ew[i] >= lim && !dep[ev[i]])
						dep[q[tail++] = ev[i]] = dep[u] + 1;
			}
			return dep[t];
		}
		
		int dfs(int u, int flow) {
			if (u == t || !flow) return flow;
			int res = 0;
			for (int &i = cur[u]; i; i = ne[i]) {
				if (ew[i] >= lim && dep[ev[i]] == dep[u] + 1) {
					int k = dfs(ev[i], min(flow, ew[i]));
					if (!k) dep[ev[i]] = 0;
					ew[i] -= k, ew[i ^ 1] += k;
					flow -= k, res += k;
					if (!flow) break;
				}
			}
			return res;
		}
		
		void dinic() {
			while (bfs()) {
				for (int i = 1; i <= n; i++) cur[i] = h[i];
				maxflow += dfs(s, inf);
			}
		}
		
		void work(int _s, int _t) {
			s = _s, t = _t;
			for (lim = inf >> 1; lim; lim >>= 1)
				dinic();
		}
	} nt;
	
	constexpr int N = 3e4 + 10;
	int kase, T;
	bool vis[N];
	int pos, vl[N], vr[N], tagp[N], tags[N];
	int edoin[N], edoout[N], edpin[N], edpout[N], edsin[N], edsout[N];
	
	void init(int c, int t) {
		kase = c, T = t;
	}
	
	vector<int> perm(int n) {
		pos = 0;
		for (int i = n - 2; ~i; i--) {
			int val = query(0, i);
			if (!val) {
				pos = i + 1;
				break;
			} else vl[i] = val;
		}
		for (int i = 1; i <= pos; i++)
			vr[i] = query(i, n - 1);
		vl[n - 1] = vr[0] = n;
		int O = 4 * n + 1, S = 4 * n + 2, T = 4 * n + 3;
		#define POS(__X__) (__X__)
		#define VAL(__X__) (n + (__X__))
		#define PRE(__X__) (2 * n + (__X__))
		#define SUR(__X__) (3 * n + (__X__))
		nt.init(4 * n + 3);
		for (int i = 1; i <= n; i++)
			nt.addedge(S, POS(i), 1),
			nt.addedge(VAL(i), T, 1),
			edoin[i] = nt.addedge(POS(i), O, 1),
			edpin[i] = nt.addedge(POS(i), PRE(i), 1),
			edsin[i] = nt.addedge(POS(i), SUR(i), 1);
		for (int i = 1; i < n; i++)
			nt.addedge(PRE(i), PRE(i + 1), nt.inf);
		for (int i = n; i > 1; i--)
			nt.addedge(SUR(i), SUR(i - 1), nt.inf);
		for (int i = 0; i < n; i++) vis[i] = false;
		nt.addedge(POS(pos + 1), VAL(0 + 1), 1), vis[0] = true;
		for (int i = 0; i < n; i++)
			tags[i] = 1, tagp[i] = n;
		for (int i = pos; i < n - 1; i++) {
			if (vl[i] != vl[i + 1]) {
				vis[vl[i]] = true, tags[vl[i]] = max(tags[vl[i]], i + 2);
				for (int j = 1; j < vl[i]; j++)
					vis[j] = true, tagp[j] = min(tagp[j], i + 1);
				edsout[vl[i]] = nt.addedge(SUR(i + 1) + 1, VAL(vl[i] + 1), 1);
			}
		}
		for (int i = pos; i >= 1; i--) {
			if (vr[i] != vr[i - 1]) {
				vis[vr[i]] = true, tagp[vr[i]] = min(tagp[vr[i]], i);
				for (int j = 1; j < vr[i]; j++)
					vis[j] = true, tags[j] = max(tags[j], i + 1);
				edpout[vr[i]] = nt.addedge(PRE(i), VAL(vr[i] + 1), 1);
			}
		}
		for (int i = 0; i < n; i++) {
//			cout << i << ": " << tagp[i] << ' ' << tags[i] << endl;
			if (tagp[i] < n) edpout[i] = nt.addedge(PRE(tagp[i]), VAL(i + 1), 1);
			if (tags[i] > 1) edsout[i] = nt.addedge(SUR(tags[i]), VAL(i + 1), 1);
		};
		for (int i = 0; i < n; i++) if (!vis[i])
			edoout[i] = nt.addedge(O, VAL(i + 1), 1);
		nt.work(S, T);
		if (nt.maxflow != n) {
			// what the hell?
			// what the data doing?
			// 我的刀盾？
			// 如果执行到这里，我就写挂了 doge
			// 刀 蛤蟆data(dog) 盾
			return vector<int>();
		}

		vector<int> res(n, 0);
		// 处理全中转节点的贡献
		{
			vector<int> voin, voout;
			for (int i = 1; i <= n; i++)
				if (nt.ew[edoin[i]]) voin.push_back(i);
			for (int i = 0; i < n; i++)
				if (nt.ew[edoout[i]]) voout.push_back(i);
			assert(voin.size() == voout.size());					// XXX assert
			for (int i = 0; i < (int) voin.size(); i++)
				res[voin[i] - 1] = voout[i];
		}
		// 处理前缀中转的贡献
		{
			vector<int> vpin;
			vector<pii> vpout;
			for (int i = 1; i <= n; i++)
				if (nt.ew[edpin[i]]) vpin.push_back(i);
			for (int i = 0; i < n; i++)
				if (nt.ew[edpout[i]]) vpout.emplace_back(edpout[i], i);
			sort(vpout.begin(), vpout.end(), greater<pii>()); // 按相对于位置的顺序排序，先插进来的对应的位置最大
			assert(vpin.size() == vpout.size());					// XXX assert
			for (int i = 0; i < (int) vpin.size(); i++)
				res[vpin[i] - 1] = vpout[i].second;
		}
		// 计算后缀中转的贡献
		{
			vector<int> vsin;
			vector<pii> vsout;
			for (int i = 1; i <= n; i++)
				if (nt.ew[edsin[i]]) vsin.push_back(i);
			for (int i = 0; i < n; i++)
				if (nt.ew[edsout[i]]) vsout.emplace_back(edsout[i], i);
			sort(vsout.begin(), vsout.end(), less<pii>()); // 同样的，按照相对于位置的顺序排序，不过先插进来的对应的位置最小
			assert(vsin.size() == vsout.size());					// XXX assert
			for (int i = 0; i < (int) vsin.size(); i++)
				res[vsin[i] - 1] = vsout[i].second;
		}

		return res;
		#undef POS
		#undef VAL
		#undef PRE
		#undef SUR
	}
}

void init(int c, int t) {
	xuezy::init(c, t);
}

vector<int> perm(int n) {
	return xuezy::perm(n);
}

