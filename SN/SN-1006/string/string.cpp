//邓洛克 SN-1006 西安市铁一中学 
#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,T,n,k,m;
string s,ans;
char t[105];
void dfs(int cur){
	if(ans != "") return;
	if(cur == m + 1){
		bool flag = false;
		int cnt = 0;
		for(int i = 1;i <= m;i++){
			string now;
			for(int j = i;j <= m;j++){
				now += t[j];
				if(now == s) flag = true;
				if(now < s) cnt++;
			}
		}
		if(flag && cnt == k){
			for(int i = 1;i <= m;i++){
				ans += t[i];
			}
		}
		return;
	}
	t[cur] = '0';
	dfs(cur + 1);
	t[cur] = '1';
	dfs(cur + 1);
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> C >> T;
	while(T--){
		cin >> n >> k >> s;
		if(n <= 15 && k <= 200){
			for(m = n;;m++){
				if(m > 15){
					cout << "Impossible" << endl;
					break;
				}
				ans = "";
				dfs(1);
				if(ans != ""){
					cout << ans << endl;
					break;
				}
			}
		}
		else{
			int num = n * (n + 1) / 2 - 1;
			if(num > k){
				cout << "Impossible" << endl;
				continue;
			}
			for(int i = n;;i++,num += (n - 1)){
				if(num == k){
					for(int j = 1;j <= i;j++){
						cout << 0;
					}
					cout << endl;
					break;
				}
				if(num > k){
					cout << "Impossible" << endl;
					break;
				}
			}
		}
	}
	return 0;
}
