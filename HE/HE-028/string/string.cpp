#include<bits/stdc++.h>
#define Ch(L , R) (cid >= L && cid <= R)
using namespace std;

const int M = 3010;
int cid , T , n , k , s[M] , s_[M];
string str;

void sol1(){
	int tr = 0;
	for(int i = 0; i < n; ++i) tr = tr << 1 | s[i];
	for(int i = n; i <= 15; ++i)
		for(int j = 0; j < (1 << i); ++j){
			int ch = 0 , cnt = 0;
			string cur;
			for(int u = 0; u < i; ++u) cur += (j >> u & 1) + '0';
			for(int u = 0; u < i; ++u)
				for(int v = 1; u + v <= i; ++v){
					if(cur.substr(u , v) < str) ++cnt;
					else if(cur.substr(u , v) == str) ch = 1;
				}
			if(ch && cnt == k){ cout<<cur<<'\n'; return ; }
		}
	cout<<"Impossible\n";
}
int f[M] , g[M] , t0[M] , c0[M] , t1[M] , c1[M];
int f0(int x){ return x * (x + 1) / 2; }
int cal(int x){ return x < n ? f0(x) : (n - 1) * (x - n + 1) + f0(n - 1); }
void sol2(){
	memset(f , 0x3f , sizeof(f)) , memset(g , 0x3f , sizeof(g));
	f[0] = 0;
	for(int i = 1; i <= k; ++i){
		for(int j = 1; j < n && cal(j) <= i; ++j){
			int i_ = i - cal(j);
			if(f[i_] + j + 1 < f[i]) f[i] = f[i_] + j + 1 , t0[i] = j;
			if(g[i_] + j + 1 < g[i]) g[i] = g[i_] + j + 1 , t1[i] = j , c1[i] = 1;
		}
		for(int j = n; cal(j) <= i; ++j){
			int i_ = i - cal(j);
			if(f[i_] + j + 1 < f[i]) f[i] = f[i_] + j + 1 , t0[i] = j;
			if(f[i_] + j + 1 < g[i]) g[i] = f[i_] + j + 1 , t1[i] = j , c1[i] = 0;
			if(g[i_] + j + 1 < g[i]) g[i] = g[i_] + j + 1 , t1[i] = j , c1[i] = 1;
		}
	}
	if(g[k] > 1e9){ cout<<"Impossible\n"; return ; }
	int r = k , t = 1;
	while(r){
		if(t){
			for(int i = 0; i < t1[r]; ++i) cout<<'0';
			t = c1[r] , r -= cal(t1[r]);
		} else{
			for(int i = 0; i < t0[r]; ++i) cout<<'0';
			r -= cal(t0[r]);
		}
		if(r) cout<<'1';
	}
	cout<<'\n';
}
int ch[M] , ans[M];
void sol3(){
	if(cal(n) > k){ cout<<"Impossible\n"; return ; }
	int u = 1;
	while(f0(u) < k) ++u;
	if(f0(u) - f0(u - n + 1) <= k){
		k = f0(u) - k;
		for(int i = 1; i <= u; ++i) ch[i] = 0;
		for(int i = u - n + 1; i; --i) if(k >= i) k -= i , ch[i] = 1;
		for(int i = 1 , p = -2e9; i <= u; ++i){
			if(ch[i]) p = i;
			ans[i] = (i < p + n);
		}
		for(int i = u; i; --i) cout<<ans[i];
		cout<<'\n';
	} else cout<<"Impossible\n"; return ;
}

signed main(){
	freopen("string.in" , "r" , stdin) , freopen("string.out" , "w" , stdout);
	ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);

	cin>>cid>>T;
	while(T--){
		cin>>n>>k>>str;
		for(int i = 0; i < n; ++i) s[i] = str[i] - '0';
		if(Ch(1 , 3)) sol1();
		else if(Ch(4 , 6)) sol2();
		else if(Ch(7 , 9)) sol3();
		else cout<<"Impossible\n";
	}

	return 0;
}