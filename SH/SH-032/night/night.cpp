#include<bits/stdc++.h>
#define int long long
using namespace std;
const int INF = 1e18 + 7;
char buf[1<<20],*p1,*p2;
#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf,1,1<<20,stdin),p1 == p2) ? 0 : *p1++)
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
int c,T,n,m;
int a[300],b[300],col[300],sa[300];
bool dp[300][300][2];
struct node{
	int x,y,z;
};
node pre[300][300][2];
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(c),read(T);
	while(T--){
		read(n),read(m);
		int ALL = 0;
		for(int i = 1; i <= n; i++) read(a[i]),ALL ^= a[i];
		for(int i = 1; i <= m; i++) read(b[i]),ALL ^= b[i];
		if(ALL){
			puts("No");
			continue;
		}
		if(c >= 1 && c <= 2){
			int len = n - m;
			bool flag = 0;
			for(int s = 0; s < (1LL << len); s++){
				deque<int>qq;
				for(int i = 1; i <= n; i++) qq.push_back(a[i]);
				for(int i = 1; i <= len; i++){
					int op = (s >> (i - 1)) & 1LL;
					if(!op){
						int x = qq.back();
						qq.pop_back();
						x ^= qq.back();
						qq.pop_back();
						qq.push_front(x);
					}
					else{
						int x = qq.front();
						qq.pop_front();
						x ^= qq.front();
						qq.pop_front();
						qq.push_back(x);
					}
				}
				bool f = 1;
				int id = 0;
				while(!qq.empty()){
					int x = qq.front();
					id++;
					f &= (x == b[id]);
					qq.pop_front();
				}
				if(f){
					puts("Yes");
					flag = 1;
					for(int i = 1; i <= len; i++){
						int op = (s >> (i - 1)) & 1LL;
						if(!op) printf("2 ");
						else printf("1 ");
					}
					printf("\n");
					break;
				}
			}
			if(!flag) puts("No");
			continue;
		}
		else if(c == 3){
			puts("Yes");
			for(int i = 1; i <= n - m; i++) printf("1 ");
			printf("\n");
		}
		else if(c >= 4 && c <= 6){
			int ql = -1,qr = -1;
			if(n % 3 == 0){
				for(int l = 1; l <= n; l++){
					for(int r = 1; r <= n; r++){
						if(r % 3 != 0) continue;
						if(l % 3 == 1) continue;
						int vv = 0;
						if(l <= r){
							for(int i = l; i <= r; i++) vv ^= a[i];
							if(vv == b[1]){
								ql = l,qr = r;
								break;
							}
						}
						else{
							for(int i = l; i <= n; i++) vv ^= a[i];
							for(int i = 1; i <= r; i++) vv ^= a[i];
							if(vv == b[1]){
								ql = l,qr = r;
								break;
							}
						}
					}
				}
			}
			else if(n % 3 == 1){
				for(int l = 1; l <= n; l++){
					for(int r = 1; r <= n; r++){
						if(r % 3 != 2) continue;
						if(l % 3 == 0) continue;
						int vv = 0;
						if(l <= r){
							for(int i = l; i <= r; i++) vv ^= a[i];
							if(vv == b[1]){
								ql = l,qr = r;
								break;
							}
						}
						else{
							for(int i = l; i <= n; i++) vv ^= a[i];
							for(int i = 1; i <= r; i++) vv ^= a[i];
							if(vv == b[1]){
								ql = l,qr = r;
								break;
							}
						}
					}
				}
			}
			else{
				for(int l = 1; l <= n; l++){
					for(int r = 1; r <= n; r++){
						if(r % 3 != 1) continue;
						if(l % 3 == 2) continue;
						int vv = 0;
						if(l <= r){
							for(int i = l; i <= r; i++) vv ^= a[i];
							if(vv == b[1]){
								ql = l,qr = r;
								break;
							}
						}
						else{
							for(int i = l; i <= n; i++) vv ^= a[i];
							for(int i = 1; i <= r; i++) vv ^= a[i];
							if(vv == b[1]){
								ql = l,qr = r;
								break;
							}
						}
					}
				}
			}
			if(ql == -1){
				puts("No");
				continue;
			}
			puts("Yes");
			for(int i = 1; i <= n; i++) col[i] = 0;
			if(ql <= qr){
				for(int i = ql; i <= qr; i++) col[i] = 1;
			}
			else{
				for(int i = ql; i <= n; i++) col[i] = 1;
				for(int i = 1; i <= qr; i++) col[i] = 1;
			}
			deque<int>qq;
			for(int i = 1; i <= n; i++) qq.push_back(i);
			while((int)qq.size() > 2){
				int x = qq.front();
				qq.pop_front();
				int y = qq.front();
				if(col[x] == col[y]){
					qq.pop_front();
					printf("1 ");
					qq.push_back(x);
					continue;
				}
				qq.push_front(x);
				x = qq.back();
				qq.pop_back();
				y = qq.back();
				qq.pop_back();
				printf("2 ");
				qq.push_front(x);
			}
			printf("\n");
		}
		else if(c >= 7 && c <= 11){
			if((n - m) % 3 != 0){
				puts("No");
				continue;
			}
			memset(dp,0,sizeof(dp));
			dp[n][m][0] = 1;
			for(int i = 1; i <= n; i++) sa[i] = sa[i - 1] ^ a[i];
			for(int i = n; i >= 1; i--){
				for(int j = m; j >= 1; j--){
					for(int o = 0; o < 2; o++){
						if(!dp[i][j][o]) continue;
						for(int k = i; k >= 1; k -= 3){
							if((sa[i] ^ sa[k - 1]) == b[j]){
								if(k == i){
									dp[k - 1][j - 1][1] = 1;
									pre[k - 1][j - 1][1] = {i,j,o};
								}
								else if(!o){
									dp[k - 1][j - 1][0] = 1;
									pre[k - 1][j - 1][0] = {i,j,o};
								}
							}
						}
					}
				}
			}
			if(dp[0][0][0] || dp[0][0][1]){
				puts("Yes");
				node tmp;
				if(dp[0][0][0]) tmp = {0,0,0};
				else tmp = {0,0,1};
				vector<int>vc;
				while(tmp.x != n){
					node oo = pre[tmp.x][tmp.y][tmp.z];
					if(oo.x != tmp.x + 1){
						vc.push_back(oo.x - tmp.x);
					}
					tmp = oo;
				}
				reverse(vc.begin(),vc.end());
				for(int i = 0; i < (int)vc.size(); i++){
					int ooo = vc[i];
					int x = (ooo - 1) / 3;
					for(int j = 1; j < x; j++){
						printf("2 2 1 ");
					}
					printf("2 2 ");
				}
				for(int i = 0; i < (int)vc.size(); i++){
					printf("1 ");
				}
				printf("\n");
			}
			else{
				puts("No");
			}
		}
	}
	return 0;
}
