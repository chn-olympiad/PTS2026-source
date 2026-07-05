#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn = 30005;
int id, a[maxn];
void init(int c, int t) {
	id = c;
    return;
}
std::vector<int> perm(int n) {
//	cout << id << endl;
	std::vector<int> b;
	b.clear();
//	if(id <= 3){
		int l = 0, r = 0;
		for(int i = 0;i < n;i++) a[i] = 0;
		for(int i = 0;i < n;i++){
			int x = query(0, i);
			if(x != 0){
				a[i] = -1;
				l = r = i;
				break;
			}
		}
//		cout << l << ' ' << r << endl;
		for(int i = 1;i < n;){
			if(l != 0){
				int x = query(0, r);
				if(x > i){
					int xx = 1, yy = l - 1, p = 0, d = x;
					while(xx <= yy){
						int mid = (xx + yy) / 2;
						x = query(mid, r);
						if(x > i) p = mid, d = x, xx = mid + 1;
						else yy = mid - 1;
					}
					for(int k = p;k < r && i != d;k++){
						if(a[k]) continue;
						a[k] = i;
						i++;
					}
					l = p;
				}
			}
			if(r != n - 1){
				int x = query(l, n - 1);
				if(x > i){
					int xx = r + 1, yy = n - 2, p = n - 1, d = x;
					while(xx <= yy){
						int mid = (xx + yy) / 2;
						x = query(l, mid);
						if(x > i) p = mid, d = x, yy = mid - 1;
						else xx = mid + 1;
					}
					for(int k = p;k > l && i != d;k--){
						if(a[k]) continue;
						a[k] = i;
						i++;
					}
					r = p;
				}
			}
			
//			for(int j = l - 1;j >= 0;j--){
//				int x = query(j, r);
//				if(x > i){
//					for(int k = j;k < r && i != x;k++){
//						if(a[k]) continue;
//						a[k] = i;
//						i++;
//					}
//					l = j;
//					break;
//				}
//			}
////			cout << i << ' ' << l << ' ' << r << endl;
//			for(int j = r + 1;j < n;j++){
//				int x = query(l, j);
//				if(x > i){
//					for(int k = j;k > l && i != x;k--){
//						if(a[k]) continue;
//						a[k] = i;
//						i++;
//					}
//					r = j;
//					break;
//				}
//			}
//			cout << i << ' ' << l << ' ' << r << endl;
		}
//		for(int i = 0;i < n;i++) cout << a[i] << ' ';
//		cout << endl;
		for(int i = 0;i < n;i++){
			if(a[i] == -1) a[i] = 0;
			b.push_back(a[i]);
		}
//	}	
	return b;
//    return ;
}

