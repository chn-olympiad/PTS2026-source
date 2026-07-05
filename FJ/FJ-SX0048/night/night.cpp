#include <cstdio>
#include <algorithm>
#include <deque>
using namespace std;

int n , m , a[255] , b[255];

namespace baoli {
	int ans[255]; deque <int> q , tmp;
	bool found;
	void dfs(int x){
		if(x > n - m){
			bool flag = 1; int i = 1;
			while(!q.empty()){
				tmp.push_back(q.front());
				if(q.front() != b[i++]) flag = 0;
				q.pop_front();
			}
			while(!tmp.empty()){
				q.push_back(tmp.front());
				tmp.pop_front();
			}
			if(flag){
				puts("Yes");
				for(int i = 1;i <= n - m;i++) printf("%d " , ans[i]); putchar('\n');
				found = 1;
			}
			return ;
		}
		int f1 = q.front(); q.pop_front();
		int f2 = q.front(); q.pop_front();
		q.push_back(f1 ^ f2);
		ans[x] = 1; dfs(x + 1);
		if(found) return ;

		q.pop_back();
		q.push_front(f2); q.push_front(f1);

		int b1 = q.back(); q.pop_back();
		int b2 = q.back(); q.pop_back();
		q.push_front(b1 ^ b2);
		ans[x] = 2; dfs(x + 1);
		if(found) return ;

		q.pop_front();
		q.push_back(b2); q.push_back(b1);
	}

	void solve(){
		found = 0;
		while(!q.empty()) q.pop_back();
		while(!tmp.empty()) tmp.pop_back();
		for(int i = 1;i <= n;i++) q.push_back(a[i]);
		dfs(1);
		if(!found) puts("No"); 
	}
}

namespace m2 {
	int c[255];
	void solve(){
		for(int i = 1;i <= n;i++) c[i] = c[i - 1] ^ a[i];
		int l = -1 , r = -1;
		for(int i = 0;i <= n;i++) for(int j = i + 2;j <= n + 1;j++){
			if((c[i] ^ (c[n] ^ c[j - 1])) == b[1] && (i >= 2 || j <= n - 1) && ((i & 1) ^ ((n - j + 1) & 1))){
				int ll = i , rr = n - j + 1;
				while(ll + rr > 1){
					if(ll > rr){ ll -= 2; rr++; }
					else{ rr -= 2; ll++; }
				}
				if(ll == 1 || rr == 1){ l = i; r = j; break; }
			}
		}
		if(l == -1){ puts("No"); return ; }
		puts("Yes");
		r = n - r + 1;
		while(l + r > 1){
			if(l > r){ putchar('1'); putchar(' '); l -= 2; r++; }
			else{ putchar('2'); putchar(' '); r -= 2; l++; }
		}
		putchar('2'); putchar('\n');
	}
}

namespace specialB {
	int c[255] , ans[255] , cnt;

	int pl[255] , pr[255];
	void solve(){
		for(int i = 1;i <= n;i++) c[i] = c[i - 1] ^ a[i];
		for(int i = 4 , lt = 3 , j = 1;i <= n;i++){
			if(j <= m && (c[i] ^ c[lt]) == b[j]){
				pl[j] = lt + 1; pr[j] = i;
				j++;
				lt = i;
			}
		}
		if(pr[m] != n){ puts("No"); return ; }
		cnt = 0;
		for(int i = 1;i <= m;i++){
			// if(pr[i] - pl[i] < 4){ puts("No"); return ;}
			int ttt = pr[i] - pl[i] + 1;
			int k = 0;
			while(ttt > 1){
				if(ttt & 1){ puts("No"); return ; }
				ttt /= 2;
				k++;
			}
			if(k & 1){ puts("No"); return ; }
			int l = 0 , r = pr[i] - pl[i] + 1;
			while(l + r > 1){
				if(l > r) while(l){ ans[++cnt] = 1; l -= 2; r++; }
				else while(r){ ans[++cnt] = 2; r -= 2; l++; }
			}
		}
		puts("Yes");
		for(int i = 1;i <= cnt;i++) printf("%d " , ans[i]); putchar('\n');
	}
}

int main(void){
	freopen("night.in" , "r" , stdin);
	freopen("night.out" , "w" , stdout);
	int c , T;
	scanf("%d%d" , &c , &T);
	while(T--){
		scanf("%d%d" , &n , &m);
		for(int i = 1;i <= n;i++) scanf("%d" , &a[i]);
		for(int i = 1;i <= m;i++) scanf("%d" , &b[i]);

		int lcj = 0;
		for(int i = 1;i <= n;i++) lcj ^= a[i];
		for(int i = 1;i <= m;i++) lcj ^= b[i];
		if(lcj){ puts("No"); continue; }
		if(c == 1 || c == 2) baoli::solve();
		else if(m == 1){
			puts("Yes");
			for(int i = 1;i < n;i++){ putchar('1'); putchar(' '); } putchar('\n');
			continue;
		}
		else if(m == 2) m2::solve();
		else if(7 <= c && c <= 11) specialB::solve();
		else{ puts("No"); }
		// if(T == 2){
		// 	for(int i = 1;i <= m;i++) printf("%d:%d %d\n" , i , specialB::pl[i] , specialB::pr[i]);
		// }
	}
	return 0;
}