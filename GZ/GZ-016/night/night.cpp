//GZ-016 李星宸
// 遵义市第四中学
#include <bits/stdc++.h>

using namespace std;
long long NUM, T, n, m;
long long a[300];
long long b[300];
long long num[300];
long long cnt;
long long ans[300];
long long sum;
bool dfs(long long opt, long long now[], long long head, long long tail, long long len){
	if(opt == 1){
		head += 2;
		tail += 1;
		len--;
		now[tail] = now[head - 2] ^ now[head - 1];
//		cout << opt << " " << now[head - 2] << "　" << now[head - 1] << " " <<  now[tail] << "\n";
	}else{
		tail -= 2;
		head -= 1;
		len--;
		now[head] = now[tail + 1] ^ now[tail + 2];
//		cout << opt << " " << now[tail + 1] << "　" << now[tail + 2] << " " <<  now[head] << "\n";
	}
	if(len == m){
//		cout << opt << "!!!!!!!!!!" << "\n";
		for(int i = head; i <= tail; i++){
			
//			cout << b[i - head + 1] << " " << now[i] << "\n";
 			if(b[i - head + 1] != now[i]){
				return false;
			}
		}
		return true;
	}
	if(dfs(1, now, head, tail, len)){
		cnt++;
		ans[cnt] = 1;
		return true;
	}
	if(dfs(2, now, head, tail, len)){
		cnt++;
		ans[cnt] = 2;
		return true;
	}
	return false;
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	cin >> NUM >> T;
	for(int er_mao = 1; er_mao <= T;er_mao++){
		sum = 0;
		cin >> n >> m;
		for(int i = 1; i <= n; i++){
			cin >> a[i];
			sum = sum ^ a[i];
		}
		for(int i = 1; i <= m; i++){
			cin >> b[i];
		}
		if(n == m){
			for(int i = 1; i <= n; i++){
				if(a[i] == b[i]){
					if(i == n){
						cout << "Yes" << "\n";
						cout << "\n";
					}
				}else{
					break;
				}
			}
			continue;
		}
		if(m == 1){
			if(sum != b[1]){
				cout << "No" << "\n";
				continue;
			}
			cout << "Yes" << "\n";
			for(int i = 1; i <= n - 1; i++){
				cout << 2 << " ";
			}
			cout << "\n";
			continue;
		}
		if(NUM == 1 || NUM == 2){
			for(int i = 1; i <= n; i++){
				num[i + 50 - 1] = a[i];
			}
			cnt = 0;
			if(dfs(1, num, 50, 50 + n - 1, n)){
//				cout << "1!!!!!!!!!!!" << "\n" ; 
				cout << "Yes" << "\n";
				cout << 1 << " ";
				for(int i = cnt; i > 0; i--){
					cout << ans[i] << " ";
				}
				cout << "\n";
 				continue;
			}
			cnt = 0;
			if(dfs(2, num, 50, 50 + n - 1, n)){
//				cout << "2!!!!!!!!!!!" << "\n" ; 
				cout << "Yes" << "\n";
				cout << 2 << " ";
				for(int i = cnt; i > 0; i--){
					cout << ans[i] << " ";
				}
				cout << "\n";
 				continue;
			}
			cout << "No" << "\n"; 
		}else{
			cout << "No" << "\n";
		}
	}
	return 0;
}
