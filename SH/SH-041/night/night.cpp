#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(int i = a;i <= b;++i)
#define per(i,a,b) for(int i = b;i >= a;--i)
inline ll read(){
	ll x = 0,f = 1;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')f = -1;
		c = getchar();
	}
	while('0' <= c && c <= '9')x = x * 10 + c - '0',c = getchar();
	return x * f;
}
void write(ll x){
	if(x < 0)x = -x;
	if(x > 9)write(x / 10);
	putchar(x % 10 + '0');
	return;
}
#define N 756
ll c,_,n,m,a[N],b[N],s,q[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c = read(),_ = read();
	while(_--){
		n = read(),m = read();
		s = 0;
		rep(i,1,n)a[i] = read(),s ^= a[i];
		rep(i,1,m)b[i] = read(),s ^= b[i];
		if(s != 0){
			puts("No");
			continue;
		}
		if(c == 3){
			puts("Yes");
			rep(i,1,n - m)printf("1 ");
			puts("");
		}
		if(c <= 2){
			bool ok = 0;
			rep(i,0,(1 << (n - m)) - 1){
				rep(j,1,n)q[j + n] = a[j];
				ll l = n + 1,r = n + n;
				rep(j,0,n - m - 1){
					if((i >> j) & 1)q[l - 1] = q[r] ^ q[r - 1],--l,--r,--r;
					else q[r + 1] = q[l] ^ q[l + 1],++r,++l,++l;
				}
				bool fl = 0;
				rep(j,l,r)if(q[j] != b[j - l + 1]){fl = 1;break;}
				rep(j,l,r)q[j] = 0;
				if(!fl){
					puts("Yes");
					rep(j,0,n - m - 1)cout << ((i >> j) & 1) + 1 << " ";
					cout << endl;
					ok = 1;
					break;
				}
			}
			if(!ok)puts("No");
		}
	}
	return 0;
}