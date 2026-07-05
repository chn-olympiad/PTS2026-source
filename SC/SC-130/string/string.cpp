#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
template<typename _Tp>
void read(_Tp &x){
    x = 0;
    char c = getchar();
    while(!('0' <= c && c <= '9')) c = getchar();
    while('0' <= c && c <= '9') x = (x << 1) + (x << 3) + c - '0', c = getchar();
}
string s, ans, x;
const int MAXN = 1009, K = 3009;
int n, k, jc[MAXN][K][2];
bool f, dp[MAXN][K][2];
void dfs(int t){
    if(f) return;
    bool ck = false, found = false;
    int len = t - 1;
	if(len >= (int)s.size()){
		for(int i = 0; i < len - (int)s.size() + 1; i++){
			if(x.substr(i, s.size()) == s) found = true;
		}
	}
    
    if(len >= (int)s.size() && found){
        int cnt = 0;
        for(int i = 0; i < len; i++){
            for(int j = i; j < len; j++){
                if(x.substr(i, j - i + 1) < s){
					cnt++;
				}
            }
        }
		if(cnt == k) ck = 1;
    }
    if(ck){
        f = true;
        ans = x;
        return;
    }
    if(t > 15){
        return;
    }
    x += '0';
    dfs(t + 1);
    x.pop_back();
    x += '1';
    dfs(t + 1);
    x.pop_back();
}
int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int c, t;
    read(c), read(t);
    while(t--){
        scanf("%d%d", &n, &k);
        cin >> s;
        if(n <= 15){
            x = "";
            f = false;
            dfs(1);
            if(!f) printf("Impossible\n");
            else {
                cout << ans << '\n';
            }
        }else{
            int sz = s.size();
            if((2 * k + sz * sz - sz) % (2 * sz)){
                printf("Impossible\n");
            }else{
                int len = (2 * k + sz * sz - sz) / (2 * sz);
                for(int i = 1; i <= len; i++) putchar('0');
                putchar(10);
            }
        }
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
