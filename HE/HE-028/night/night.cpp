#include<bits/stdc++.h>
#define Ch(L , R) (cid >= L && cid <= R)
using namespace std;

const int M = 255 , B = 50;
int cid , T , n , m , a[M] , b[M] , xa[M] , xb[M];

int dch , dans[255];
void dfs(int l , int r , int c){
	if(dch) return ;
	if(r - l + 1 == m){
		int ch = 1;
		for(int i = 1; i <= m && ch; ++i) ch &= a[l + i - 1] == b[i];
		if(ch) dch = 1;
	} else{
		int p = a[l - 1] , u = a[l] , v = a[l + 1];
		int q = a[r + 1] , x = a[r - 1] , y = a[r];
		a[r + 1] = u ^ v , dans[c] = 1 , dfs(l + 2 , r + 1 , c + 1) , a[r + 1] = q;
		if(dch) return ;
		a[l - 1] = x ^ y , dans[c] = 2 , dfs(l - 1 , r - 2 , c + 1) , a[l - 1] = p;
	}
}
void sol1(){
	for(int i = n; i; --i) a[i + B] = a[i];
	dch = 0 , dfs(1 + B , n + B , 0);
	if(dch){
		cout<<"Yes\n";
		for(int i = 0; i < n - m; ++i) cout<<dans[i]<<' ';;cout<<'\n';
	} else cout<<"No\n";
}
void sol2(){
	cout<<"Yes\n";
	for(int i = 0; i < n - m; ++i) cout<<"2 ";;cout<<'\n';
}
void ml(int x){
	while(x >= 3) cout<<"1 1 2 " , x -= 3;
	if(x == 2) cout<<"1 ";
}
void mr(int x){
	while(x >= 3) cout<<"2 2 1 " , x -= 3;
	if(x == 2) cout<<"2 ";
}
void f1(){ cout<<"Yes\n"; }
void sol(int u , int v){
	while(u > 3) cout<<"1 1 2 " , u -= 3;
	while(v > 3) cout<<"2 2 1 " , v -= 3;
	if(u == 1 && v == 2) cout<<"2 1 ";
	if(u == 2 && v == 1) cout<<"1 2 ";
	if(u == 2 && v == 0) cout<<"1 ";
	if(u == 0 && v == 2) cout<<"2 ";
}
void sol3(){
	if(n == 2){
		if(a[1] == b[1] && a[2] == b[2]) cout<<"Yes\n\n";
		else cout<<"No\n";
	} else{
		for(int i = 1; i < n; ++i){
			int u = i % 3 - 1 , v = (n - i) % 3 - 1;
			if(!~u || !~v) continue;
			if(u ^ v && xa[i] == b[2]){
				cout<<"Yes\n";
				if(u) ml(i) , ml(n - i);
				else ml(i) , mr(n - i);
				cout<<'\n';
				return ;
			} else if(!(u ^ v) && xa[i] == b[1]){
				cout<<"Yes\n";
				if(u) ml(i) , ml(n - i);
				else ml(i) , mr(n - i);
				cout<<'\n';
				return ;
			}
		}
		for(int i = 1; i <= n; ++i)
			for(int j = i; j <= n; ++j){
				int u = (i - 1) % 3 , v = (n - j) % 3 , w = (j - i + 1) % 3 , p = xa[j] ^ xa[i - 1];
				if(u == v) continue;
				if(u - v == 1){
					if(w == 1 && p == b[2]){ sol(u , v) , ml(w) , cout<<'\n'; return ;}
					else if(w == 2 && p == b[1]){ sol(u , v) , ml(w) , cout<<'\n'; return ;}
				} else if(v - u == 1){
					if(w == 1 && p == b[1]){ sol(u , v) , mr(w) , cout<<'\n'; return ;}
					else if(w == 2 && p == b[2]){ sol(u , v) , mr(w) , cout<<'\n'; return ;}
				} else if(u - v == 2){
					if(w == 1 && p == b[1]){ sol(u , v) , mr(w) , cout<<'\n'; return ;}
					else if(w == 2 && p == b[2]){ sol(u , v) , mr(w) , cout<<'\n'; return ;}
				} else if(v - u == 2){
					if(w == 1 && p == b[2]){ sol(u , v) , ml(w) , cout<<'\n'; return ;}
					else if(w == 2 && p == b[1]){ sol(u , v) , ml(w) , cout<<'\n'; return ;}
				}
			}
	}
	cout<<"No\n";
}

signed main(){
	freopen("night.in" , "r" , stdin) , freopen("night.out" , "w" , stdout);
	ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0);

	cin>>cid>>T;
	while(T--){
		cin>>n>>m;
		for(int i = 1; i <= n; ++i) cin>>a[i] , xa[i] = xa[i - 1] ^ a[i];
		for(int i = 1; i <= m; ++i) cin>>b[i] , xb[i] = xb[i - 1] ^ b[i];
		if(xa[n] == xb[m]){
			if(Ch(1 , 2)) sol1();
			else if(Ch(3 , 3)) sol2();
			else if(Ch(4 , 6)) sol3();
			else cout<<"No\n";
		} else cout<<"No\n";
	}

	return 0;
}