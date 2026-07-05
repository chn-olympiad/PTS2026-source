#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned ll
#define db double
#define pir pair<int, int>
#define fs first
#define sc second
#define Ciallo true
ll read(){
	ll f = 1, s = 0;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		s = s * 10 + c - '0';
		c = getchar();
	}
	return f * s;
}
char s[210];
int n,k;
namespace Box1{
	int cmp(int T, int l, int r){
		for(int i = 1;i <= min(n, r - l + 1); ++i){
			int Snow = s[i] - '0';
			int Tnow = (T & (1 << (l + i - 2))) ? 1 : 0;
			if(Tnow > Snow)return -1;
			if(Tnow < Snow)return 1;
		}
		if(r - l + 1 == n)return 0;
		if(r - l + 1 > n)return -1;
		else return 1;
	}
		
	bool chk(int T, int len){
		bool flag = false;
		int cnt = 0;
		
		for(int l = 1;l <= len; ++l){
			for(int r = l;r <= len; ++r){
				int ret = cmp(T, l, r);
				if(ret == 0)flag = Ciallo;
				else if(ret == 1){
//					cerr << l << " " << r << endl;
					++ cnt;
				}
			}
		}
//		cerr << cnt << " " << flag << endl;
			
		return flag && (cnt == k);
	}
		
	void work(){
		
//		chk(10, 4);
		
		for(int i = n;i <= 15; ++i){
			for(int T = 0;T < (1 << i); ++T){
				
				if(chk(T, i)){
				
					for(int k = 0;k < i; ++k){
						if(T & (1 << k))cout << 1;
						else cout << 0;
					}
					cout << endl;
					return;
				}
			}
		}
		cout << "Impossible\n";
		return;
	}
}

namespace BoxB{

	struct Node{
		int op, i, j;
	};
	Node pre[2][2010][2010];
	bool f[2][2010][2010];
	bool ans[410];
	
	void clearall(){
		memset(pre, 0, sizeof(pre));
		memset(f, 0, sizeof(f));
		memset(ans, 0, sizeof(ans));
	}
	
	void work(){
		clearall();
		
		if(n == 1){
			cout << "Impossible\n";
			return;
		}else if(n == 2){
			if(k < n){
				cout << "Impossible\n";
				return;
			}else{
				for(int i = 1;i <= k; ++i)cout << 0;
				cout << endl;
				return;
			}
		}
		
		f[0][0][0] = Ciallo;
		for(int p = 0;p <= 1; ++p){
			for(int i = 0;i <= 1010; ++i){
				for(int j = 0;j <= k; ++j){
					if(!f[p][i][j])continue;
					for(int r = i + 1;r <= 1010; ++r){
						int coef = 0;
						int cnt = r - i - 1;
						if(cnt < n){
							coef = cnt * (cnt + 1) / 2;
							if(j + coef <= k)f[p][r][j + coef] = Ciallo, pre[p][r][j + coef] = (Node){p, i, j};
						}else{
							coef = (n - 1) * n / 2;
							coef += (cnt - n + 1) * (n - 1);
							if(j + coef <= k)f[1][r][j + coef] = Ciallo, pre[1][r][j + coef] = (Node){p, i, j};
						}
					}
				}
			}	
		}
		
		for(int i = 1;i < 1010; ++i){
			if(f[1][i + 1][k]){
				cerr << i << endl;
				int np = 1, ni = i + 1, nj = k;
				while(ni){
					int _np = pre[np][ni][nj].op, _ni = pre[np][ni][nj].i, _nj = pre[np][ni][nj].j;
					ans[_ni] = 1;
					np = _np, ni = _ni, nj = _nj;
				}
				for(int j = 1;j <= i; ++j){
					if(ans[j])cout << 1;
					else cout << 0;
				}
				cout << endl;
				return;
			}
		}
		cout << "Impossible\n";
	}

}
//
//namespace BoxC{
//	
//	void work(){
//		int sum = 0;
//		
//	}
//}

int c,t;
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	cin >> c >> t;
	while(t --){
		cin >> n >> k;
		for(int i = 1;i <= n; ++i)cin >> s[i];
		if(c <= 3)BoxA::work();
		else BoxB::work();
	}
	
	return 0;
}

