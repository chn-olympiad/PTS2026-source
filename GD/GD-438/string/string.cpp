#include <bits/stdc++.h>
using namespace std;
int n,k,len,a[205],tmp[20];
bool check() {
	for(int l = 1,r = n;r <= len;l++,r++) {
		bool flag = 1;
		for(int i = 1;i <= n;i++) {
			if(tmp[l + i - 1] != a[i]) {
				flag = 0;
				break;
			}
		}
		if(flag)  return 1;
	}
	return 0;
}
bool cmp(int l,int r) {
	for(int i = l,j = 1;i <= r && j <= n;i++,j++) {
		if(tmp[i] < a[j])  return 1;
		if(tmp[i] > a[j])  return 0;
	}
	return r - l + 1 < n;
}
int calc() {
	int res = 0;
	for(int l = 1;l <= len;l++) {
		for(int r = l;r <= len;r++) {
			if(cmp(l,r))  res++; 
		}
	}
	return res;
}
void solve1() {
	for(len = n;len <= 15;len++) {
		for(int st = 0;st < (1 << len);st++) {
			for(int i = 0;i < len;i++)  tmp[i + 1] = ((st >> i) & 1);
			if(!check())  continue;
			if(calc() == k) {
				for(int i = 1;i <= len;i++)  cout << tmp[i];
				cout << '\n';
				return;
			}
		}
	}
	cout << "Impossible\n";
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int IDX,T;  cin >> IDX >> T;
	while(T--) {
		cin >> n >> k;
		for(int i = 1;i <= n;i++) {
			char c;  cin >> c;
			a[i] = c - '0';
		}
		if(IDX >= 1 && IDX <= 3)  solve1(); 
	}
	return 0;
}
