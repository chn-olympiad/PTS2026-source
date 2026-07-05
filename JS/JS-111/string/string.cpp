#include<bits/stdc++.h>
using namespace std;

int C, T;
int N, K;
int cnt = 0;
string s;


int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	cin >> C >> T;
	while (T --){
		cin >> N >> K;
		cin >> s;
		cnt = 0;
		for (int st = 0; st < s.size(); st ++){
			for (int cur = 0; st + cur < s.size(); cur ++){
				if (s[cur] < s[st + cur])
					break;
				cnt ++;
			}
		}
		cnt --;
	}
	
	return 0;
}
