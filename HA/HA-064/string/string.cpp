

#include <algorithm>
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <utility>

using namespace std;

int c;
int t;
int n;
int k;
string str;
string newStr;
int newCal;
string zero = "0";
string one = "1";

void cal0 () {
	int ans = 0;
	for (int i = 0; i < str.size(); i++) {
		for (int j = i; j < str.size(); j++) {
			ans += str.substr(i, j + 1) < str;
		}
	}
	newCal = ans;
}

void cal1 () {
	int ans = 0;
	string t;
	for (int i = 0; i < newStr.size(); i++) {
		t += newStr[i];
		ans += t < str;
	}
	newCal = ans;
}

void cal2 () {
	int ans = 0;
	string t;
	for (int i = newStr.size() - 1; i >= 0; i--) {
		t = newStr[i] + t;
		ans += t < str;
	}
	newCal = ans;
}

int main () {
	
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);
	
	cin >> c >> t;
	for (int index = 1; index <= t; index++) {
		cin >> n >> k >> str;
		
		if (0 <= c && c <= 3) {
			queue<pair<string, int>> q;
			cal0 ();
			q.emplace(str, newCal);
			
			while (true) {
				if (q.empty()) {
					cout << "Impossible" << endl;
					break;
				}
				
				string nowStr = q.front().first;
				int nowCc = q.front().second;
				q.pop();
				
				if (nowCc == k) {
					cout << nowStr << endl;
					break;
				}
				if (nowCc > k) {
					continue;
				}
				if (nowStr.size() > 15) {
					cout << "Impossible" << endl;
					break;
				}
				
				newStr = zero + nowStr;
				cal1();
				if (newCal) {
					q.emplace(newStr, nowCc + newCal);
				}
				
				newStr = one + nowStr;
				cal1();
				if (newCal) {
					q.emplace(newStr, nowCc + newCal);
				}
				
				newStr = nowStr + zero;
				cal2();
				if (newCal) {
					q.emplace(newStr, nowCc + newCal);
				}
				
				newStr = nowStr + one;
				cal2();
				if (newCal) {
					q.emplace(newStr, nowCc + newCal);
				}
			}
			continue;
		}
		
		cout << "Impossible" << endl;
	}
	
	return 0;
}