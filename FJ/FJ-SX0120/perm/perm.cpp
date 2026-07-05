#include <bits/stdc++.h>
#define Yassert(cond, msg) if (!(cond)) { cout << msg << " : line " << __LINE__ << endl; }
#define Ydebug(a) cout << #a << " = " << (a) << endl;
//using namespace std;
//using std::freopen;
using std::cin;
using std::cout;
using std::endl;
using std::string;
using std::pair;
using std::map;
using std::set;
using std::vector;


#include "perm.h"
// i need complete "init" and "perm"
// i can use query(l, r)

using pii = pair<int, int>;
map<pii, int> history;

int global_c, current_n;

int smart_query(int l, int r) {
	if (l > r) {
		std::swap(l, r);
	}
	if (l < 0 || r >= current_n) {
		cout << "warning: ["<< l << ", " << r <<"] out of range(maybe correct?)" << endl;
		if (l < 0) l = 0;
		if (r >= current_n) r = current_n - 1;
	}
	auto it = history.find(pii(l, r));
	if (it != history.end()) {
		//cout << "[" << l << ", " << r <<"] has been queried" << endl;
		return it->second;
	} else {
		return history[pii(l, r)] = query(l, r);
	}
}

void init(int c, int t) {
	//freopen("perm.in","r",stdin);
	//freopen("perm.out","w",stdout);
	global_c = c;
	return;
}

std::vector<int> ybyJudge(int n) {
	cout << string(10, '-') << "new_task_begining" << string(10, '-') << endl;
	while (true) {
		char sign;
		int l, r;
		cout << "yby: query what?" << endl;
		cin >> sign;
		if (sign == '?') {
			cin >> l >> r;
			cout << "result of [" << l <<", " << r <<"]: " << smart_query(l, r) << endl;
		} else if (sign == '!') {
			break;
		} else {
			cout << "invalid query! " << endl;
		}
	}
	std::vector<int> ret(n);
	for (int &x : ret) cin >> x;
	cout << "finished, please wait to judge..." << endl;
	return ret;
}

int get0(int n) {
	int l = 0, r = n - 1;
	while (l < r) {
		int mid = (l + r) >> 1;
		if (smart_query(l, mid) > 0) {
			r = mid;
		} else {
			l = mid + 1;
		}
	}
	return l;
}

pii get01(int n) {
	int pos0 = -1, pos1 = -1;
	
	int l0 = 0, r0 = n - 1, l1 = 0, r1 = n - 1;
	while (l0 == l1) {
		Yassert(r0 == r1, "OOE");
		int mid = (l0 + r0) >> 1;
		int q_res1 = smart_query(l0, mid);
		if (q_res1 > 1) {
			l1 = l0;
			r1 = r0 = mid;
		} else if (q_res1 == 1) {
			r0 = mid;
			l1 = mid + 1;
		} else {
			int q_res2 = smart_query(mid + 1, r0);
			if (q_res2 > 1) {
				l1 = l0 = mid + 1;
				r1 = r0;
			} else if (q_res2 == 1) {
				l0 = mid + 1;
				r1 = mid;
			} else {
				Yassert(0,"OOE");
			}
		}
	}
	
	while (l0 < r0) {
		int mid = (l0 + r0) >> 1;
		if (smart_query(l0, mid) > 0) {
			r0 = mid;
		} else {
			l0 = mid + 1;
		}
	}
	
	pos0 = l0;
	
	while (l1 < r1) {
		
		if (l1 == pos0) l1++;
		if (r1 == pos0) r1--;
		if (l1 == r1) break;
		
		int mid = (l1 + r1) >> 1;
		if (pos0 <= mid){
			if (smart_query(pos0, mid) > 1) {
				r1 = mid;
			} else {
				l1 = mid + 1;
			}
		} else {
			if (smart_query(mid + 1, pos0) > 1) {
				l1 = mid + 1;
			} else {
				r1 = mid;
			}
		}
	}
		
	Yassert(l1 == r1, "OOE");
		
	pos1 = l1;
		
	Yassert(pos0 != pos1, "OOE");
	
	return pii(pos0, pos1);
}

std::vector<int> planA(int n) {
	
	int l = 0, r = l, nxt = 1;
	if (global_c != 9 && global_c != 10) {
		l = r = get0(n);
	}
	vector<int> ret(n, -1);
	set<int> empty_pos;
	ret[l] = 0;
	
	while (nxt < n) {
		//cout<<"AAGH"<<endl;
		
		int wl = 1, wr = std::max(l - 0, n - 1 - r);
		
		for (int wi = wl; wi <= wr; wi++) {
			int new_l = std::max(l - wi, 0);
			int new_r = std::min(r + wi, n - 1);
			if (smart_query(new_l, new_r) > nxt) {
				wl = wr = wi;
				break;
			}
		}
		
		int new_l = std::max(l - wl, 0);
		int new_r = std::min(r + wl, n - 1);
		int new_nxt = -1;
		int q_res = smart_query(new_l, r);
		if (q_res > nxt) {
			new_nxt = q_res;
			ret[new_l] = nxt;
			for (int i = new_l + 1; i < l; i++) {
				empty_pos.insert(i);
			}
			l = new_l;
		} else {
			new_nxt = smart_query(l, new_r);
			ret[new_r] = nxt;
			for (int i = r + 1; i < new_r; i++) {
				empty_pos.insert(i);
			}
			r = new_r;
		}
		
		//cout<<"hey?"<<endl;
		
		vector<int> erase_queue;
		nxt++;
		//if (nxt == 1) Ydebug(new_nxt);
		for (int p : empty_pos) {
			if (nxt >= new_nxt) break;
			Yassert(ret[p] == -1, "OOE");
			ret[p] = nxt++;
			
			/*if (nxt == 26) {
				Ydebug(ret[p]);
				Ydebug(p);
			}*/
			erase_queue.push_back(p);
		}
		
		//cout<<"ha!"<<endl;
		
		for (int p : erase_queue) {
			empty_pos.erase(p);
		}
		
		nxt = new_nxt;
		//cout << "we get " << l << " " << r << endl;
	}
	
	
	set<int> val;
	
	for (int i = 0; i < n; i++) {
		val.insert(i);
	}
	
	for (int i = 0; i < n; i++) {
		if (ret[i] != -1) {
			val.erase(ret[i]);
		}	
	}
	
	for (int i = 0; i < n; i++) {
		if (ret[i] == -1) {
			Yassert(!val.empty(), "OOE");
			ret[i] = *val.begin();
			val.erase(val.begin());
		}
	}
	
	/*for (int i = 0; i < n; i++) {
		//if (i == 3) cout << "{";
		cout << ret[i] << " ";
		//if (i == 70) cout << "}";
	}*/
	//cout << endl;
	
	return ret;
}

std::vector<int> planC(int n) {
	
	int l = get0(n), r = l, nxt = 1;
	vector<int> ret(n, -1);
	set<int> empty_pos;
	ret[l] = 0;
	
	while (nxt < n) {
		//cout<<"AAGH"<<endl;
		
		int wl = 1, wr = std::max(l - 0, n - 1 - r);
		while (wl < wr) {
			int wmid = (wl + wr) / 2;
			int new_l = std::max(l - wmid, 0);
			int new_r = std::min(r + wmid, n - 1);
			if (smart_query(new_l, new_r) > nxt) {
				wr = wmid;
			} else {
				wl = wmid + 1;
			}
		}
		
		int new_l = std::max(l - wl, 0);
		int new_r = std::min(r + wl, n - 1);
		int new_nxt = -1; // = smart_query(new_l, new_r);
		
		/*if (nxt == 1) {
			Ydebug(new_l);
			Ydebug(new_r);
			exit(2);
		}*/
		
		// qpqpqpqpqpqpqpqpqpqp
		/*
		Yassert(new_nxt >= nxt, "OOE");
		
		if (new_nxt < nxt) {
			cout << new_nxt << " " << nxt << " " << l << " " << r << " ";
			Ydebug(new_l);
			Ydebug(new_r);
			exit(0);
		}
		*/
		
		//cout<<"wow"<<endl;
		
		int q_res = smart_query(new_l, r);
		if (q_res > nxt) {
			new_nxt = q_res;
			ret[new_l] = nxt;
			for (int i = new_l + 1; i < l; i++) {
				empty_pos.insert(i);
			}
			l = new_l;
		} else {
			new_nxt = smart_query(l, new_r);
			ret[new_r] = nxt;
			for (int i = r + 1; i < new_r; i++) {
				empty_pos.insert(i);
			}
			r = new_r;
		}
		
		//cout<<"hey?"<<endl;
		
		vector<int> erase_queue;
		nxt++;
		//if (nxt == 1) Ydebug(new_nxt);
		for (int p : empty_pos) {
			if (nxt >= new_nxt) break;
			Yassert(ret[p] == -1, "OOE");
			ret[p] = nxt++;
			
			/*if (nxt == 26) {
				Ydebug(ret[p]);
				Ydebug(p);
			}*/
			erase_queue.push_back(p);
		}
		
		//cout<<"ha!"<<endl;
		
		for (int p : erase_queue) {
			empty_pos.erase(p);
		}
		
		nxt = new_nxt;
		//cout << "we get " << l << " " << r << endl;
	}
	
	
	set<int> val;
	
	for (int i = 0; i < n; i++) {
		val.insert(i);
	}
	
	for (int i = 0; i < n; i++) {
		if (ret[i] != -1) {
			val.erase(ret[i]);
		}	
	}
	
	for (int i = 0; i < n; i++) {
		if (ret[i] == -1) {
			Yassert(!val.empty(), "OOE");
			ret[i] = *val.begin();
			val.erase(val.begin());
		}
	}
	
	/*for (int i = 0; i < n; i++) {
		//if (i == 3) cout << "{";
		cout << ret[i] << " ";
		//if (i == 70) cout << "}";
	}*/
	//cout << endl;
	
	return ret;
}

std::vector<int> perm(int n) {
	history.clear();
	current_n = n;
	vector<int> ret;
	if ((global_c <= 3 || global_c == 13 || global_c == 14)) {
		ret = planC(n);
	} else {
		ret = planA(n);
	}
	return ret;
}

/*
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	return 0;
}
*/

// looks like things r going interesting...

// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

/*
input1

0 1
6
4 2 3 5 0 1

input2

0 10
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50
100
80 79 50 5 83 91 39 28 85 95 30 59 35 18 55 0 15 68 9 4 48 81 14 75 89 23 37 19 52 57 40 62 38 51 13 54 71 76 12 60 44 25 24 78 21 97 8 43 67 45 11 2 32 46 36 6 58 47 3 53 20 99 88 66 42 10 87 49 73 65 93 41 29 72 98 16 84 17 90 31 92 27 63 74 70 69 82 34 22 33 56 1 77 96 61 26 7 86 94 64
100
83 35 5 69 78 25 48 30 24 6 49 12 99 50 38 51 81 34 42 29 26 59 23 20 56 62 68 15 87 11 52 3 53 40 44 98 4 55 84 79 96 95 71 31 0 45 14 77 36 67 82 72 9 97 10 89 47 1 61 90 93 8 65 2 16 70 94 28 18 21 46 73 22 43 92 58 39 19 33 63 32 57 60 64 88 37 75 85 74 86 13 66 41 7 76 17 80 91 54 27
100
56 8 61 15 19 14 52 12 65 86 16 2 48 64 89 26 96 20 1 95 44 4 58 22 24 45 94 29 50 49 70 38 93 33 43 72 40 75 69 54 46 39 76 66 10 83 85 6 88 42 62 23 60 91 71 18 0 59 31 78 51 80 92 13 30 5 97 25 41 77 57 81 47 67 55 21 37 98 36 7 73 90 3 34 84 28 87 35 32 99 74 82 53 11 17 68 9 27 79 63
100
71 74 70 39 7 16 66 85 93 28 88 32 42 96 63 1 9 94 78 23 92 98 68 11 53 55 10 45 95 75 0 3 48 82 38 25 27 30 18 51 37 31 15 69 56 60 99 81 29 59 2 97 47 52 64 50 57 91 80 65 77 14 24 41 83 34 73 61 44 20 19 46 54 84 76 35 67 33 58 89 5 13 49 12 36 79 26 86 62 40 21 87 90 72 43 4 6 22 8 17
100
37 3 25 33 94 59 95 45 49 85 4 7 32 60 24 56 27 52 73 30 79 86 54 26 80 21 29 61 34 97 0 17 47 53 43 70 82 28 40 67 76 75 35 16 22 96 42 63 13 39 1 99 72 15 69 18 89 23 5 66 84 62 77 14 50 41 71 11 88 57 81 83 78 93 87 36 6 90 2 44 20 65 51 48 91 12 10 74 98 9 68 31 64 19 58 92 38 46 55 8
100
94 5 8 84 26 29 6 48 76 9 57 79 31 78 75 54 55 0 11 60 16 69 44 56 15 13 51 34 12 81 90 19 96 7 62 45 58 50 17 77 43 63 97 73 99 23 68 30 98 38 36 53 28 25 80 1 39 20 41 3 83 88 74 61 93 40 64 65 82 70 18 66 46 33 32 85 27 95 72 49 42 59 4 52 21 47 22 14 37 24 89 87 35 92 91 71 86 67 2 10
100
53 37 40 42 41 47 2 98 11 99 86 0 52 5 67 12 29 94 73 66 70 7 43 58 81 77 39 36 30 15 95 62 61 34 75 1 79 65 51 35 83 38 31 50 16 4 91 3 8 6 90 13 17 63 72 82 32 57 64 10 44 71 80 9 24 68 33 97 19 88 25 21 87 74 23 93 46 18 89 60 28 26 78 49 45 55 92 54 27 85 84 59 22 76 48 69 56 96 14 20
100
17 50 96 83 74 57 8 61 31 35 41 56 45 53 29 12 18 79 51 91 62 42 87 47 24 82 81 66 52 92 1 88 28 36 39 77 44 86 32 67 6 90 75 9 84 69 71 2 65 26 76 5 11 46 98 7 16 38 95 25 30 72 68 63 64 34 23 27 21 70 19 93 43 0 22 78 73 4 48 20 80 40 33 3 14 49 89 55 97 58 94 59 99 60 15 37 85 13 54 10
100
50 52 62 71 7 22 47 95 51 34 99 41 29 59 98 1 89 76 27 65 5 94 83 84 32 16 43 17 75 68 4 64 61 73 81 24 38 11 56 42 85 3 13 28 67 23 31 63 54 33 44 58 91 90 37 19 48 35 0 10 88 69 25 45 40 30 18 77 20 80 2 21 53 36 79 9 70 60 6 74 39 82 78 92 12 49 46 72 26 8 97 96 14 57 55 93 66 87 15 86

input3
1 1
16
15 13 12 7 6 3 0 1 2 4 5 8 9 10 11 14

*/

/*
WA!

0 10
100
72 29 40 {61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7  41 1 81 91 44 8  5  12 35 80 88 36 68 73 21 10 23 4  43 92 18 38 30 19 3  96 79 25 15 22 94 85 37 13 9  55 76 82 69 14 77 84 2} 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50
72 29 3  {4  26 5  7  8  9  10 12 13 6 14 15 16 0 17 18 19 20 21 22 23 24 25 27 28 30 1 31 32 33 34 35 36 37 38 39 40 41 43 44 45 46 47 48 49 51 52 53 54 55 56 57 58 59 60 61 62 63 64 65 66 67 68 69 70 71 73 2} 74 75 76 77 78 79 80 81 82 83 84 85 86 87 88 89 90 91 92 93 94 95 11 96 97 42 98 99 50
*/
