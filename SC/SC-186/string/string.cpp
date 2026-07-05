#include<bits/stdc++.h>
using namespace std;
#define LL long long
#define PII pair<string, int>
const int N = 205, M = 3e3 + 5;
int n, K;
string str; 
inline void run(){
	cin >> n >> K;
	cin >> str;
	int cnt = 0;
	for(int l = 0; l < n; ++l){
		for(int r = l; r < n; ++r){
			string tmp = "";
			for(int k = l; k <= r; ++k){
				tmp += str[k];
			}
			if(tmp < str) ++cnt;
		}	
	}
	if(cnt > K){
		cout << "Impossible\n";
		return;
	}
	if(K == cnt){
		cout << str << '\n';
		return;
	}
	queue<PII> q;
	q.push({str, cnt});
//	cerr << cnt << '\n';
	while(!q.empty()){
		PII cur = q.front(); q.pop();
		string s = cur.first;
		string tmp = "0"; int num = cur.second + (tmp < str);
		for(int i = 0; i < s.size(); ++i){
			tmp += s[i];
			if(tmp < str) ++num;
		}
		if(num == K){
			cout << tmp << '\n';
			return;
		}
		if(num < K && num > cur.second){
			q.push({tmp, num});
		}
		tmp = "1"; num = cur.second + (tmp < str);
		for(int i = 0; i < s.size(); ++i){
			tmp += s[i];
			if(tmp < str) ++num;
		}
		if(num == K){
			cout << tmp << '\n';
			return;
		}
		if(num < K && num > cur.second){
			q.push({tmp, num});
		}
		tmp = "0"; num = cur.second + (tmp < str);
		for(int i = s.size() - 1; i >= 0; --i){
			tmp = s[i] + tmp;
			if(tmp < str) ++num;
		}
		if(num == K){
			cout << tmp << '\n';
			return;
		}
		if(num < K && num > cur.second){
			q.push({tmp, num});
		}
		tmp = "1"; num = cur.second + (tmp < str);
		for(int i = s.size() - 1; i >= 0; --i){
			tmp = s[i] + tmp;
			if(tmp < str) ++num;
		}
		if(num == K){
			cout << tmp << '\n';
			return;
		}
		if(num < K && num > cur.second){
			q.push({tmp, num});
		}
	}
	cout << "Impossible\n";
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	int c, T;
	cin >> c >> T;
	/*
	if(c >= 4 && c <= 6){
		while(T--) run4();
		return 0;
	}
	*/
	while(T--) run();
	return 0;
}
