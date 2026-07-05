#include "perm.h"
#include <bits/stdc++.h>
#define ll long long
#define vc vector
#define vci vc<int>
#define psb push_back
using namespace std;
int op;
queue<int> q;
void init(int c, int t) {
	op = c;
    return;
}
std::vector<int> perm(int n) {
	vci ans;
	ans.clear();
	for(int i = 0; i < n; i++) ans.psb(0);
	int l = 0, r = n - 1, cnt = 0;
	if(op == 9 || op == 10) l = r = 0;
	else{
		while(l < r){
			int mid = (l + r) / 2;
			cnt++;
			if(query(0, mid)) r = mid;
			else l = mid + 1;
		}
	}
//	cout << cnt << endl;
	int L = l, R = r;
	if(op == 13 || op == 14){
		for(int i = 1; i < n;){
			if(L && query(0, R) > i){
				int l = 0, r = L - 1;
				while(l < r){
					int mid = (l + r + 1) / 2;
					if(query(mid, R) > i) l = mid;
					else r = mid - 1;
				}
				for(int j = l + 1; j < L; j++) q.push(j);
				L = l;
				ans[L] = i++;
			}
			else{
//				cout << "!!!" << endl;
				int l = R + 1, r = n - 1;
				while(l < r){
					int mid = (l + r) / 2;
					if(query(L, mid) > i) r = mid;
					else l = mid + 1;
				}
//				cout << r << ' ' << query(L, r) << ' ' << query(L, r - 1) << endl;
				for(int j = R + 1; j < r; j++) q.push(j);
				R = r;
				ans[R] = i++;
			}
			int j = query(L, R) - 1;
			while(i <= j) ans[q.front()] = i, q.pop(), i++;
//			cout << L << ' ' << R << endl;
		}
    	return ans;
	}
	for(int i = 1; i < n;){
		int x = query(0, R), j;
		if(L && x > i){
//			cout << '1' << endl;
			int ccf_zuogeren = 0;
			while(!ccf_zuogeren){
				j = query(--L, R);
				cnt++;
				if(j > i) break;
				q.push(L);
			}
			ans[L] = i++;
		}
		else{
//			cout << '2' << endl;
			int ccf_zuogeren = 0;
			while(!ccf_zuogeren){
				j = query(L, ++R);
				cnt++;
//				cout << R << endl;
				if(j > i) break;
				q.push(R);
//				cout << "!!!!" << endl;
			}
			ans[R] = i++;
		}
		j--;
//		cout << i << ' ' << j << ' ' << q.size() << endl;
		while(i <= j) ans[q.front()] = i, q.pop(), i++;
//		cout << L << ' ' << R << endl;
	}
//	cout << cnt << endl;
    return ans;
}
