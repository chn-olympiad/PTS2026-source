#include <cstdio>
#include <algorithm>
#include <cstring>
using namespace std;

int c , T , n , k;
char s[205];

namespace s0 {
	void solve(){
		for(int m = 1;;m++){
			int sum = (n - 1) * (m + m + 2 - n) >> 1;
			if(sum > k){ puts("Impossible"); return ; }
			if(sum == k){
				printf("%d\n" , m);
				for(int i = 1;i <= m;i++) putchar('0');
				putchar('\n');
				return ;
			}
		}
	}
}

namespace baoli {
	int t[20] , m;
	int ss;
	bool found;
	void dfs(int x){
		if(x > m){
			bool fff = 0;
			for(int i = 1;i <= m;i++){
				bool flag = 1;
				for(int j = 1;j <= n;j++)
					if(s[j] != t[i + j - 1] + '0'){ flag = 0; break; }
				if(flag){ fff = 1; break; }
			}
			if(!fff) return ;
			int sum = 0;
			for(int l = 1;l <= m;l++) for(int r = l;r <= m;r++){
				int tt = 0;
				for(int i = l;i <= r;i++) tt = (tt << 1) + t[i];
				sum += (tt < ss);
			}
			if(sum == k){
				for(int i = 1;i <= m;i++) printf("%d" , t[i]); putchar('\n');
				found = 1;
				// for(int l = 1;l <= m;l++) for(int r = l;r <= m;r++){
				// 	int tt = 0;
				// 	for(int i = l;i <= r;i++) tt = (tt << 1) + t[i];
				// 	if(tt < ss) printf("%d %d:%d<%d\n" , l , r , tt , ss);
				// }
			}
			return ;
		}
		t[x] = 0; dfs(x + 1);
		if(found) return ;
		t[x] = 1; dfs(x + 1);
		if(found) return;
	}

	void solve(){
		ss = 0;
		found = 0;
		for(int i = 1;i <= n;i++) ss = (ss << 1) + (s[i] - '0');
		for(m = n;m <= 15;m++){
			dfs(1);
			if(found) return ;
		}
		puts("Impossible");
	}
}

int main(void){
	freopen("string.in" , "r" , stdin);
	freopen("string.out" , "w" , stdout);
	scanf("%d%d" , &c , &T);
	while(T--){
		scanf("%d%d%s" , &n , &k , s + 1);
		if(4 <= c && c <= 6) s0::solve();
		else baoli::solve();
	}
	return 0;
}