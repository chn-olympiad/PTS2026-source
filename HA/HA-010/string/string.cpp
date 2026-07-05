#include<bits/stdc++.h>
using namespace std;
#define int long long
constexpr int inf = 0x3f3f3f3f3f3f3f3f;
constexpr int mod = 998244353;
constexpr int N = 1e5+5;

int n, k;
string s;

inline void Clear(vector<int> &x){
	vector<int> y(21);
	swap(x, y);
	return ;
} 

void solve(){
	cin >> n >> k;
	cin >> s;
	string umy = "11111111111111111111111111111";
	function<void(int, string, int)> check = [&](int now, string merry, int x)->void{
		if(now > x){
			int cnt = 0;
			for(int i = 0; i < (int)merry.size(); i++){
				string ruru;
				for(int j = i; j < (int)merry.size(); j++){
					ruru.push_back(merry[j]);
					if(ruru < s){
						cnt++;
					}
					else {
						break;
					}
					if(cnt > k){
						return ;
					}
				}
			}
			if(cnt != k) return ;
			for(int l = 0; l < (int)(merry.size()-s.size()+1); l++){
				int r = l+s.size()-1;
				string ruru;
				for(int j = l; j <= r; j++){
					ruru.push_back(merry[j]);
				}
				if(ruru == s){
//					cout << merry
					if(umy > merry){
						umy = merry;
					}
					return ;
				}
			}
			return ;
//			cout<< "111111111111111" << endl;
		}
		check(now+1, merry+"0", x);
		check(now+1, merry+"1", x);
	};
	for(int i = s.size(); i <= 1e6; i++){
		umy = "1111111111111111111111111111111";
		check(1, "", i);
		if(umy != "1111111111111111111111111111111"){
			goto work;
		}
	}
	cout << "Impossible\n";
	return ;
	work:;
	cout << umy << "\n";
}

void solveA(){
	cin >> n >> k;
	cin >> s;
	string umy = "11111111111111111111111111111";
	function<void(int, string, int)> check = [&](int now, string merry, int x)->void{
		if(now > x){
			int cnt = 0;
			for(int i = 0; i < (int)merry.size(); i++){
				string ruru;
				for(int j = i; j < (int)merry.size(); j++){
					ruru.push_back(merry[j]);
					if(ruru < s){
						cnt++;
					}
					else {
						break;
					}
					if(cnt > k){
						return ;
					}
				}
			}
			if(cnt != k) return ;
			for(int l = 0; l < (int)(merry.size()-s.size()+1); l++){
				int r = l+s.size()-1;
				string ruru;
				for(int j = l; j <= r; j++){
					ruru.push_back(merry[j]);
				}
				if(ruru == s){
//					cout << merry
					if(umy > merry){
						umy = merry;
					}
					return ;
				}
			}
			return ;
//			cout<< "111111111111111" << endl;
		}
		check(now+1, merry+"0", x);
		check(now+1, merry+"1", x);
	};
	for(int i = s.size(); i <= 15; i++){
		umy = "1111111111111111111111111111111";
		check(1, "", i);
		if(umy != "1111111111111111111111111111111"){
			goto work;
		}
	}
	cout << "Impossible\n";
	return ;
	work:;
	cout << umy << "\n";
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);

	int C, T;
	cin >> C >> T;
	while(T--){
		if((4 <= C && C <= 6)){
			solveA();
		}
		else {
			solve();
		}
	}
	
	return 0;
}







