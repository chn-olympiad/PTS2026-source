#include "perm.h"
#include <bits/stdc++.h>

using namespace std;

const int N = 3e4 + 10;

int bl_tag = 0;
//int atag = 0;
int btag = 0;
int ctag = 0;
vector<int> none[N]; //没有这个值的数
vector<int> has[N]; //含有这个值的数 
//vector<int> nobel[N];
int len;
int f[N]; //是否出现过 
vector<int> tr;
int fnd;
mt19937 rnd(time(0));
int g[N];

void init(int c, int t) {
	if (c >= 1 && c <= 3) { //注意修改过 
		bl_tag = 1;
	}
//	else if (c >= 9 && c <= 10) {
//		atag = 1;
//	}
	else if (c >= 11 && c <= 12) {
		btag = 1;
	}
	else if (c >= 13 && c <= 14){
		ctag = 1;
	}
	else {
		//尝试分治 
	}
    return;
}


void clr() {
	//清空
	tr.clear();
	for (int i = 0; i <= len; ++i) {
//		nobel[i].clear();
		none[i].clear(); has[i].clear();
	} 
} 

void dfs(int stp) {
	if (fnd == 1) return;
	//当前在 stp 步骤
	if (stp == len) {
		//0-n-1分配完
		for (int i = 0; i < len; ++i) {
			tr.push_back(f[i]);
		} 
		fnd = 1;
		return;
	} 
	for (auto k : has[stp]) {
		//k这个位置
		if (f[k] == -1) {
			f[k] = stp;
			dfs(stp + 1);
			f[k] = -1;
		} 
		if (fnd == 1) return;
	} 
}

void divid(int l, int r, vector<int> cur) {
//	cerr << l << " " << r << " wccas\n";
	//分拆区间 l ~ r
	if (l > r) return;
	if (l == r) {
		//分治到底部了
		for (auto k : cur) {
			none[k].push_back(l);
		} 
		return;
	} 
	int mid = l + r >> 1;
	int cnt = 0;
	while (mid > l + 1 && (rnd() & 1) && cnt <= 5) {
		mid--;
		cnt++;
	}
	cnt = 0;
	while (mid < r - 1 && (rnd() & 1) && cnt <= 5) {
		mid++;
		cnt++;
	}
	//查询当前值
//	cerr << "Alive1\n";
//	mid = l;
	int tmp = query(l, r);
//	cerr << "Alive2\n";
	cur.push_back(tmp);
//	cerr << "Alive3\n";
	divid(l, mid, cur);
	divid(mid + 1, r, cur); 
}

std::vector<int> perm(int n) {
	clr(); 
	len = n;
	if (bl_tag == 1) {
		//暴力每一个 
		for (int l = 0; l < n; ++l) {
			for (int r = l; r < n; ++r) {
				int qr = query(l, r);//查询
				for (int i = l; i <= r; ++i) {
					none[qr].push_back(i);
				} 
			}
		}
//		cerr << query(4, 4) << "\n ssssssss \n";
		for (int i = 0; i < n; ++i) {
			//枚举每个数
			fill(f, f + n + 1, 0);
			for (auto k : none[i]) {
//				cerr << k << " ";
				f[k] = 1;
			}
//			cerr << "\n";
//			cerr << "Oops\n";
			for (int j = 0; j < n; ++j) {
//				cerr << "csaadf\n";
				if (f[j] == 0) {
					has[i].push_back(j);
				} 
			}
		}
//		cerr << "un_dead\n";
//		for (int i = 0; i < n; ++i) {
//			cout << i << ": ";
//			for (auto k : has[i]) {
//				cout << k << " ";
//			}
//			cout << "\n";
//		}
		fill(f, f + n + 1, -1);
		//开始进行暴力分配
		fnd = 0;
		dfs(0);
//		cerr << "output:";
//		for (auto k : tr) {
//			cerr << k << " ";
//		}
//		cerr << "\n**************\n";
		return tr;
	} 
//	else if (atag == 1) {
//		int lastcal = 1;
//		fill(f, f + n + 1, -1);
//		f[0] = 1;
//		cerr << "asdf0\n";
//		for (int i = 1; i < n; ++i) {
//			int sf = query(0, i);
////			if (sf != lastcal) {
////				lastcal = sf;
////			} 
//			f[i] = sf;
//		}
////		cerr << "asdf1\n";
////		for (int i = 0; i < n; ++i) {
////			if (i != 0) {
////				nobel[i] = nobel[i - 1];
////			}
////			if (f[i] != -1) {
////				nobel[i].push_back(f[i]);
////			}
////		}
////		cerr << "asdf2\n";
//		for (int i = 0; i < n; ++i) {
////			for (auto k : nobel[i]) {
//			none[f[i]].push_back(i);
////			}
//		}
//		for (int i = 0; i < n; ++i) {
//			//枚举每个数
//			fill(f, f + n + 1, 0);
//			for (auto k : none[i]) {
////				cerr << k << " ";
//				f[k] = 1;
//			}
////			cerr << "\n";
////			cerr << "Oops\n";
////			cerr << i << ": ";
//			for (int j = 0; j < n; ++j) {
////				cerr << "csaadf\n";
//				if (f[j] == 0) {
//					has[i].push_back(j);
//				} 
//			}
//		}
//		has[0] = vector<int>{0};
//		for (int i = 0; i < n; ++i) {
//			cerr << i << ": ";
//			for (auto j : has[i]) {
//				cerr << j << " ";
//			}
//			cerr << "\n";
//		}
//		fill(f, f + n + 1, -1);
//		//开始进行暴力分配
//		fnd = 0;
//		cerr << "asdf\n";
//		dfs(0);
//		cerr << "output:";
//		for (auto k : tr) {
//			cerr << k << " ";
//		}
//		cerr << "\n**************\n";
//		return tr;
//	}
	else if (btag == 1) {
//		cerr << "wcadfa\n";
		fill(f, f + n + 1, -1);
		int zr_pla = -1;
		for (int i = 1; i <= n; ++i) {
			if (query(i, i) == 1) {
				zr_pla = i;
				break;//找到0 
			}
		}
//		cerr << zr_pla << "adfasfsadfasdfasdfdasfs\n";
		f[zr_pla] = 0;
		int l = zr_pla, r = zr_pla;
		for (int val = 1; val < n; ++val) {
			//暴力扩张
			if (l - 1 >= 0 && query(l - 1, r) != val) {
				l--;
				f[l] = val;
			} 
			else {
				r++;
				f[r] = val;
			}
		} 
		for (int i = 0; i < n; ++i) {
			tr.push_back(f[i]);
		}
		
//		cerr << "output:";
//		for (auto k : tr) {
//			cerr << k << " ";
//		}
//		cerr << "\n**************\n";
		return tr;
	}
	else if (ctag == 1) {
		//性质 c, 直接随机
		int zr_pla = -1;
		for (int i = 1; i <= n; ++i) {
			if (query(i, i) == 1) {
				zr_pla = i;
				break;//找到0 
			}
		}
		f[zr_pla] = 0;
		vector<int> res;
		for (int i = 1; i < n; ++i) {
			res.push_back(i); //插入值 i 
		}		 
		random_shuffle(res.begin(), res.end());
		random_shuffle(res.begin(), res.end());
		random_shuffle(res.begin(), res.end());
		auto it = res.begin();
		for (int i = 0; i < n; ++i) {
			if (i == zr_pla) continue;//下一个
			else {
				f[i] = *it;
				it++;//往后 
			} 
		}
		for (int i = 0; i < n; ++i) {
			tr.push_back(f[i]);
		}
		return tr;
	}
	else {
		//随机化分治
//		cerr << "sf\n";
		vector<int> empt;
		divid(0, n - 1, empt);
		for (int i = 0; i < n; ++i) {
			//枚举每个数
			fill(f, f + n + 1, 0);
			for (auto k : none[i]) {
				f[k] = 1;
			}
			for (int i = 0; i < n; ++i) {
				if (f[i] == 0) {
					has[i].push_back(i);
				} 
			}
		}
		fill(f, f + n + 1, -1);
		//开始进行暴力分配
		fnd = 0;
		dfs(0);
//		cerr << "output:";
//		for (auto k : tr) {
//			cerr << k << " ";
//		}
//		cerr << "\n**************\n";
		return tr;
	}
}
