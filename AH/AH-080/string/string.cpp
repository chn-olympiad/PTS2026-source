#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int c, t, n, k;
string s;

bool check(string now){
	int n = now.size(), sum = 0;
	for(int len = 1; len <= n; len ++)
		for(int i = 0; i + len - 1 < n; i ++){
			int j = i + len - 1;
			string s1 = now.substr(i, j - i + 1);
			if(s1 < s) sum ++;
		}
	int f = now.find(s);
	if(sum == k && f != string::npos) return 1;
	return 0;
}

string bfs(){
	queue<string>q;
	q.push("0"); q.push("1");
	while(1){
		string now = q.front();
		if(now.size() > 15) break;
//		cout << now << '\n';
		q.pop();
		if(check(now))
			return now;
		for(char ch = '0'; ch <= '1'; ch ++){
			string tmp = now + ch;
			q.push(tmp);
		}
	}
	return "Impossible";
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> c >> t;
	while(t --){
		cin >> n >> k >> s;
		if(c >= 0 && c <= 3)
			cout << bfs() << '\n';
		else
			cout << "Impossible\n";
	}
	return 0;
}
//Win@2026SX_Day1#AK!
