//GZ-016 李星宸
// 遵义市第四中学

#include <bits/stdc++.h>

using namespace std;

long long NUM, T;
long long n, k;
char s;
long long num[4000];
bool flag;
long long cnt;
long long dp[4000][2];
long long pre_1;
struct node{
	long long a[300];
	long long head, tail;
	long long len, now;
};
long long temp;
queue<node> q;
node t;
void bfs(){
	while(!q.empty()){
		q.pop();
	}
	t.now = 0;
	for(int i = 1; i <= n; i++){
		t.a[i + 50 - 1] = num[i];
	}
	t.head = 50;
	t.tail = 50 + n - 1;
	bool f;
	int sss;
	for(int l = 1; l < n; l++){
		for(int i = 1; i <= n - l + 1; i++){
			f = false;
			for(int j = i; j <= i + l - 1; j++){
				if(num[j] < num[j - i + 1]){
					f = true;
					t.now++;
					break;
				}
				if(num[j] > num[j - i + 1]){
					f = true;
					break;
				}
			}
			if(!f){
				t.now++;
			}
		}
	}
//	cout << "NO!!!!!!!!!!!!    " << t.now << endl;
	if(t.now > k){
		cout << "No" << "\n";		
		return;
	}
	t.len = n;
	q.push(t);
	while(!q.empty()){
		
		t = q.front();
		q.pop();
		if(t.now == k){
			for(int i = t.head; i <= t.tail; i++){
				cout << t.a[i];
			}
			cout << "\n";
			flag = true;
			return;
		}else if(t.now > k){
			continue;
		}
		
		temp = t.now;
		t.len++;
//后面加上		
		t.tail++;
		t.a[t.tail] = 1;
		t.now = temp;
		for(int l = 1; l <= t.len; l++){
			f = false;
			sss = t.tail - l + 1;
			for(int i = sss; i <= sss + l - 1; i++){
				if(t.a[i] < num[i - sss + 1]){
					f = true;
					t.now++;
					break;
				}
				if(t.a[i] > num[i - sss + 1]){
					f = true;
					break;
				}				
			}
			if(!f && l < n){
				t.now++;
			}
		}
		q.push(t);
		
		t.a[t.tail] = 0;
		t.now = temp;
		for(int l = 1; l <= t.len; l++){
			f = false;
			sss = t.tail - l + 1;
			for(int i = sss; i <= sss + l - 1; i++){
				if(t.a[i] < num[i - sss + 1]){
					f = true;
					t.now++;
					break;
				}
				if(t.a[i] > num[i - sss + 1]){
					f = true;
					break;
				}				
			}
			if(!f && l < n){
				t.now++;
			}
		}
		q.push(t);
//前面加上	
		t.head--;	
		t.tail--;
		t.a[t.head] = 1;
		t.now = temp;
		for(int l = 1; l <= t.len; l++){
			f = false;
			sss = min(t.head + l - 1, t.head + n - 1);
			for(int i = t.head; i <= sss; i++){
				if(t.a[i] < num[i - t.head + 1]){
					f = true;
					t.now++;
					break;
				}
				if(t.a[i] > num[i - t.head + 1]){
					f = true;
					break;
				}
			}
			if(!f && l < n){
				t.now++;
			}
		}
		q.push(t);
		t.a[t.head] = 0;
		t.now = temp;
		for(int l = 1; l <= t.len; l++){
			f = false;
			sss = min(t.head + l - 1, t.head + n - 1);
			for(int i = t.head; i <= sss; i++){
				if(t.a[i] < num[i - t.head + 1]){
					f = true;
					t.now++;
					break;
				}
				if(t.a[i] > num[i - t.head + 1]){
					f = true;
					break;
				}
			}
			if(!f && l < n){
				t.now++;
			}
		}
		q.push(t);		
	}
	return;
}

int main() {
	
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);

	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	cin >> NUM >> T;
	for(int er_mao = 1; er_mao <= T; er_mao++) {
		flag = false;
		cin >> n >> k;
		for(int i = 1; i <= n; i++) {
			cin >> s;
			if(s == '1') {
				num[i] = 1;
			} else {
				num[i] = 0;
			}
		}
		if(n == 1 && num[1] == 0){
			cout << "Impossible" << "\n";
			continue;
		}
		if(NUM == 0 || NUM == 1 || NUM == 2 || NUM == 3) {
			bfs();
			if(!flag){
				cout << "Impossible" << "\n";
				continue;
			}
			continue;
		}
		if(NUM == 4 || NUM == 5 || NUM == 6) {
			cnt = (n * (n + 1) / 2) - 1;
			if(cnt > k) {
				cout << "Impossible" << "\n";
				continue;
			}
			if(cnt == k) {
				for(int i = 1; i <= n; i++) {
					cout << num[i];
				}
				cout << "\n";
				continue;
			}
		}
		cout << "Impossible" << "\n";
	}

	return 0;
}
