#include <bits/stdc++.h>
using namespace std;
const int _ = 3010;
int n, t, c, k, as;
string s, cun[_], g;
bool r[_], ans, ass[_];
inline void suan(int nw){
	nw --;
	if(! nw){
		return ;
	}
	int tot = 0;
	bool f = 0;
	for(int kuai = 1; kuai <= nw; kuai ++){
		for(int i = 1; i <= nw - kuai + 1; i ++){
			int j = i + kuai - 1;
			tot ++;
			cun[tot] = "";
			for(int k = i; k <= j; k ++){
				cun[tot] += (char)r[k] + '0';
			}
			if(cun[tot] == s){
				f = 1;
			}
		}
	}
	if(! f){
		return ;
	}
	cun[++ tot] = s;
	sort(cun + 1, cun + tot + 1);
	int p;
	p = lower_bound(cun + 1, cun + tot + 1, s) - cun;
	while(cun[p] == s){
		p --;
	}
	if(p == k){
		ans = 1;
		if(nw < as){
			for(int i = 1; i <= nw; i ++){
				ass[i] = r[i];
			}
			as = nw;
		}
	}
	return ;
}
inline void baoli(int nw){
	if(nw > 15||ans){
		return ;
	}
	suan(nw);
	r[nw] = 0;
	baoli(nw + 1);
	r[nw] = 1;
	baoli(nw + 1);
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin. tie(0), cout. tie(0);
	cin >> c >> t;
while(t --){
	ans = 0;
	as = 3000;
	cin >> n >> k >> s;
	if(c >= 1 && c <= 3){
		baoli(1);
		if(ans){
			for(int i = 1; i <= as; i ++){
				cout << ass[i];
			}
			cout<<'\n';
		}
		else{
			cout << "Impossible\n";
		}
		continue;
	}
	if(c >= 4 && c <= 6){
		int i = 1;
		for(; i * (i + 1) / 2 <= k; i ++){
		}
		if(i * (i + 1) / 2 > k){
			i --;
			if(i < n){
				cout << "Impossible\n";
				continue;
			}
			if(i * (i + 1) / 2 == k){
				for(int j = 1; j <= i; j ++){
					cout << 0;
				}
				cout << '\n';
				continue;
			}
			for(int j = 1; j <= i; j ++){
				cout << 0;
			}
			cout << 1;
			int nw = i * (i + 1) / 2;
			while(nw < k){
				i = 1;
				for(; i * (i + 1) / 2 <= k - nw; i ++){
				}
				i --;
				if(i * (i + 1) / 2 == k - nw){
					for(int j = 1; j <= i; j ++){
						cout << 0;
					}
					cout << '\n';
					break;
				}
				else{
					for(int j = 1; j <= i; j ++){
						cout << 0;
					}
					cout << 1;
					nw += i * (i + 1) / 2;
				}
			}
		}
	}
	if(c >= 7 && c <= 9){
		
	}
}
	return 0;
}
