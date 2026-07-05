#include<iostream>
#include<cstring>
#include<algorithm>
#define int long long
using namespace std;
const int N = 2100;
int c, T, n, k;
string s;
bool ls(string x, string y){
	for(int i = 0; i < max(x.size(), y.size()); i++){
		if(x[i] < y[i])
			return true;
		else if(x[i] > y[i])
			return false;
	}
	return x.size() < y.size();
}
bool check(string t){
	int i, j, cnt = 0;
	string tmp;
	for(i = 0; i < t.size(); i++){
		for(j = 1; j <= t.size()-i; j++){
			tmp = t.substr(i, j);
			if(ls(tmp, s))
				cnt++;
			if(cnt > k)
				return false;
		}
	}
	if(cnt == k)
		return true;
	else
		return false;
}
void work(){
	int i, m, j, l, mx;
	string t;
	cin >> n >> k >> s;
	if(s == "0"){
		cout << "Impossible\n";
		return;
	}
	if(check(s)){
		cout << s << endl;
		return;
	}
	for(i = 1; i <= 16-n; i++){
		mx = (1<<i)-1;
		for(j = 0; j <= mx; j++){
			int tmp = j;
			for(m = 0; m <= i; m++){
				string s1 = "";
				string s2 = "";
				for(l = 1; l <= m; l++){
					if(tmp&1){
						s1 += "1";	
					}	
					else
						s1 += "0";
					tmp >>= 1;
				}
				for(l = m+1; l <= i; l++){
					if(tmp&1)
						s2 += "1";
					else
						s2 += "0";
					tmp >>= 1;
				}
				t = s1+s+s2;
				if(check(t)){
					cout << t << endl;
					return;
				}
			}
		}
	}
	cout << "Impossible\n";
}
signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while(T--){
		work();
	}
	return 0;
}
