#include<bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 1e18 + 7;
char buf[1<<20],*p1,*p2;
#define gc() getchar()
template <typename T>
inline void read(T& x){
	x = 0;
	int f = 1;
	char ch = gc();
	while(!isdigit(ch)){
		if(ch == '-') f = -1;
		ch = gc();
	}
	while(isdigit(ch)){
		x = (x << 1) + (x << 3) + ch - '0';
		ch = gc();
	}
	x *= f;
}
const int MOD = 998244353;
int qpow(int a,int b){
	int res = 1;
	for( ; b; b >>= 1){
		if(b & 1) res = (res * a) % MOD;
		a = (a * a) % MOD;
	}
	return res;
}
int c,T,n,k,m;
char s[210];
int a[210],b[5010];
bool chk(int l,int r){
	assert(l >= 1 && l <= r && r <= m);
	int lenb = r - l + 1,lena = n;
	for(int i = 1; i <= min(lena,lenb); i++){
		if(b[l + i - 1] < a[i]) return 1;
		if(b[l + i - 1] > a[i]) return 0;
	}
	return lenb < lena;
}
typedef pair<int,int> pii;
int f[4][3010],pre[4][3010];
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(c),read(T);
	while(T--){
		read(n),read(k);
		scanf("%s",s + 1);
		for(int i = 1; i <= n; i++) a[i] = s[i] - '0';
		if(c >= 1 && c <= 3){
			bool ok = 0;
			for(m = n; m <= 15; m++){
				for(int t = 0; t < (1LL << m); t++){
					for(int i = 1; i <= m; i++) b[i] = (t >> (i - 1) & 1LL);
					bool flag = 0;
					for(int st = 1; st <= m - n + 1; st++){
						bool f = 1;
						for(int i = 1; i <= n; i++) f &= (a[i] == b[st + i - 1]);
						flag |= f;
						if(flag) break;
					}
					if(!flag) continue;
					int cntt = 0;
					for(int l = 1; l <= m; l++) for(int r = l; r <= m; r++) cntt += chk(l,r);
					if(cntt == k){
						ok = 1;
						for(int i = 1; i <= m; i++) cout<<b[i];
						printf("\n");
						break;
					}
				}
				if(ok) break;
			}
			if(!ok) printf("Impossible\n");
			continue;
		}
		else if(c >= 4 && c <= 6){
			int tmp = n * (n + 1) / 2 - 1;
			if(k < tmp){
				printf("Impossible\n");
				continue;
			}
			if(n == 1){
				if(k > 0){
					printf("Impossible\n");
					continue;
				}
				printf("0\n");
				continue;
			}
			if(k == tmp){
				for(int i = 1; i <= n; i++) printf("%lld",a[i]);
				printf("\n");
				continue;
			}
			memset(f,0x3f,sizeof(f)),memset(pre,0,sizeof(pre));
			f[0][0] = 0;
			memcpy(f[1],f[0],sizeof(f[0]));
			for(int i = 1; i < n; i++){
				int xx = i * (i + 1) / 2;
				if(xx > k) break;
				for(int j = k; j >= 0; j--){
					if(f[1][j + xx] > f[0][j] + i + 1){
						f[1][j + xx] = f[0][j] + i + 1;
						pre[1][j + xx] = i;
					}
				}
			}
			memcpy(f[2],f[1],sizeof(f[1]));
			for(int i = 1; i < n; i++){
				int xx = i * (i + 1) / 2;
				if(xx > k) break;
				for(int j = k; j >= 0; j--){
					if(!f[1][j]) continue;
					if(f[2][j + xx] > f[1][j] + i + 1){
						f[2][j + xx] = f[1][j] + i + 1;
						pre[2][j + xx] = i;
					}
				}
			}
			memcpy(f[3],f[2],sizeof(f[2]));
			for(int i = 1; i < n; i++){
				int xx = i * (i + 1) / 2;
				if(xx > k) break;
				for(int j = k; j >= 0; j--){
					if(!f[2][j]) continue;
					if(f[3][j + xx] > f[2][j] + i + 1){
						f[3][j + xx] = f[2][j] + i + 1;
						pre[3][j + xx] = i;
					}
				}
			}
			pii ans = {INF,-1};
			for(int o = 0; o * (n - 1) + tmp <= k; o++){
				if(f[3][k - o * (n - 1) - tmp] < 114514){
					ans = min(ans,{o + f[3][k - o * (n - 1) - tmp],o});
				}
			}
			if(ans.second == -1){
				printf("Impossible\n");
				continue;
			}
			int o = ans.second;
			for(int i = 1; i <= n + o; i++) printf("0");
			vector<int>vcc;
			int lft = k - o * (n - 1) - tmp,lev = 3;
			while(lft > 0 && lev > 0){
				int oo = pre[lev][lft];
				if(oo) vcc.push_back(oo),lft -= oo * (oo + 1) / 2;
				lev--;
			}
			for(auto oo : vcc){
				printf("1");
				for(int i = 1; i <= oo; i++) printf("0");
			}
			printf("\n");
		}
		else{
			bool ok = 0;
			for(m = n; ; m++){
				for(int t = 0; t < (1LL << m); t++){
					for(int i = 1; i <= m; i++) b[i] = (t >> (i - 1) & 1LL);
					bool flag = 0;
					for(int st = 1; st <= m - n + 1; st++){
						bool f = 1;
						for(int i = 1; i <= n; i++) f &= (a[i] == b[st + i - 1]);
						flag |= f;
						if(flag) break;
					}
					if(!flag) continue;
					int cntt = 0;
					for(int l = 1; l <= m; l++) for(int r = l; r <= m; r++) cntt += chk(l,r);
					if(cntt == k){
						ok = 1;
						for(int i = 1; i <= m; i++) cout<<b[i];
						printf("\n");
						break;
					}
				}
				if(ok) break;
			}
			if(!ok) printf("Impossible\n");
			continue;
		}
	}
	return 0;
}
