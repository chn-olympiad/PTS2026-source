#include <bits/stdc++.h>
using namespace std;
int c, T;
int n, k, mnans;
string s;
string tos(int x, int l){
	string res = "";
	while(x){
		if(x % 2){
			res = res+'1';
		}else{
			res = res+'0';
		}
		x /= 2;
	}
	while(res.size() < l){
		res = res+'0';
	}
	return res;
}
int main(){	
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin >> c >> T;
	if(c <= 3){
		while(T--){
			cin >> n >> k;
			cin >> s;
			bool flag = false;
			for(int len = n; len <= 15; len++){
				if(n > 1)
					mnans = (len+len-n+2)*(n-1)/2;
				if(len == 4) cout << mnans << endl;
				if(mnans > k) break;
				for(int i = 0, cnt = 0; i < (1<<len); i++){
					string t = tos(i, len);
					bool f = false;
					cnt = 0;
					for(int j = 0; j+n-1 < t.size(); j++){
						for(int l = n; j+l-1 < t.size(); l++)
							if(t.substr(j, l) < s)
								cnt++;
						else if(t.substr(j, n) == s) 
							f = true;
					}
					if(!f) continue;
					if(cnt+mnans == k){
//						cout << t.substr(0, 1) << " " << s << endl;
//						cout << cnt << " " << mnans << endl;
						cout << t << endl;
						flag = true;
						break;
					}
				}
				if(flag) break;
			}
			if(!flag){
				cout << "Impossible" << endl;
			}
		}
		return 0;
	}
	if(c <= 6){
		while(T--){
			cin >> n >> k;
			cin >> s;
			mnans =  (n+2)*(n-1)/2;
			if(mnans > k || 2*k%(n-1) != 0 || (2*k/(n-1)+n-2) % 2 != 0){
				cout << "Impossible" << endl;
				continue;
			}
			//cout << (2*k/(n-1)+n-2)/2 << endl;
			for(int i = 1; i <= (2*k/(n-1)+n-2)/2; i++){
				cout << 0;
			}
			cout << endl;
		}
	}
	return 0;
}
