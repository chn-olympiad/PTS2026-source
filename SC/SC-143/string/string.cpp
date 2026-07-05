#include<bits/stdc++.h>
using namespace std;
const int N = 2e2 + 5;
int c, T;
int n, k, s[N], tar[N];
int compare(int st, int up){
	for(int i = 1; i <= up; i++){
		if(tar[st + i - 1] > s[i])return st + i - 1;
		if(tar[st + i - 1] < s[i])return 0;
	}
	return -1;
}
void PartA(){
	for(int len = n; len <= 15; len++)
		for(int i = 0; i < (1 << len); i++){
			int top = 0, ins = i;
			while(ins){
				top++;
				tar[top] = ins % 2;
				ins /= 2;
			}
			bool have = false;
			int cnt = 0;
			for(int st = 1; st <= len; st++){
				int up = min(n, len - st + 1); 
				int result = compare(st, up);
				if(result > 0)cnt += result - st;
				if(result == 0)cnt += len - st + 1;
				if(result < 0){
					have = true, cnt += up - 1;
					if(up != n)cnt++;
				}
			}
			if(have && cnt == k){
				for(int j = 1; j <= len; j++)cout << tar[j];
				cout << endl;
				return void();
			}
		}
	return puts("Impossible"), void();
}
void PartB(){
	int id = 1;
	for(int i = 0; i <= n; i++){
		if(id == k + 1){
			for(int k = 1; k <= i; k++)cout << 0;
			return puts(""), void();
		}
		if(id > k + 1)break;
	}
	int sum = (n - 2) * (n - 1) / 2, t = n - 2;
	while(sum < k + n - 1){
		sum += n - 1;
		t++;
	}
	int lst = sum - k - (n - 1);
	if(t - lst - 1 < n - 2)return puts("Impossible"), void();
	for(int i = 1; i <= t - lst - 1; i++)cout << 0;
	if(lst)cout << 1;
	for(int i = 1; i <= lst; i++)cout << 0;
	cout << endl;
	return void();
}
signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while(T--){
		cin >> n >> k;
		string o;
		cin >> o;
		for(int i = 0; i < n; i++)s[i + 1] = o[i] - '0';
		if(1 <= c && c <= 3)PartA();
		if(4 <= c && c <= 6)PartB();
	} 
	return 0;
}