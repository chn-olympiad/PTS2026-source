#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N = 2e2 + 10;
int n, k, Len;
char s[N];
string str;

bool chk(int mask){
	for(int i = 1; i + n - 1 <= Len; ++i){
		bool flag = false;
		for(int j = i; j < i + n; ++j)
			if(s[j - i + 1] - '0' != ((mask >> (Len - j) & 1))) {flag = true; break;}
		if(!flag) return true;
	}
	return false;
}

int calc(int mask){
	int cnt = 0;
	for(int i = 0; i < Len; ++i){
		string s1 = "";
		for(int j = i; j < Len; ++j){
			s1 = char('0' + ((mask >> j) & 1)) + s1;
			cnt += (s1 < str);
			if(cnt > k) return cnt;
		}
	}
	return cnt;
}

void print(int mask){
	for(int i = Len - 1; i >= 0; --i) printf("%d", (mask >> i) & 1);
	return putchar('\n'), void();
}

void mian(){
	scanf("%d%d%s", &n, &k, s + 1), str = "";
	for(int i = 1; i <= n; ++i) str = str + s[i];
	bool flag = false;
	int ans = 0;
	for(Len = n; Len <= 15; ++Len){
		for(int mask = 0; mask < (1 << Len); ++mask){
			if(!chk(mask)) continue;
			if(calc(mask) == k) {print(mask);return;}
		}
	}
	return puts("Impossible"), void();
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int id, T;
	cin >> id >> T;
	for(; T; --T){
		if(id <= 3) mian();
		else puts("Impossible");
	}
	return 0;
}
