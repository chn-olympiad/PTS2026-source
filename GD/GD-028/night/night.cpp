#include<bits/stdc++.h>
using namespace std;
int n,m,a[259],b[259];
int c[759];
char s[509];
bool srh(int l,int r,int o){
	if(r - l + 1 == m){
		bool flg = false;
		for(int i = l; i <= r; i ++){
			if(c[i] != b[i - l + 1]){
				flg = true;
				break;
			}
		}
		return !flg;
	}
	int fo = c[r + 1];
	c[r + 1] = c[l] ^ c[l + 1];
	s[o] = '0';
	if(srh(l + 2,r + 1,o + 1))
		return true;
	c[r + 1] = fo;
	fo = c[l - 1];
	c[l - 1] = c[r] ^ c[r - 1];
	s[o] = '1';
	if(srh(l - 1,r - 2,o + 1))
		return true;
	c[l - 1] = fo;
	return false;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t;
	scanf("%*d %d",&t);
	while(t--){
		scanf("%d %d",&n,&m);
		int o = 0;
		for(int i = 1; i <= 3 * n; i ++)
			c[i] = 0;
		for(int i = 1; i <= n; i ++){
			scanf("%d",&a[i]);
			c[i + n] = a[i];
			o = o ^ a[i];
		}
		for(int i = 1; i <= m; i ++){
			scanf("%d",&b[i]);
			o = o ^ b[i];
		}
		if(o != 0){
			puts("No");
			continue;
		}
		if(m == 1){
			for(unsigned i = 1; i <= n; i ++)
				b[1] ^= a[i];
			if(b[1] == 0){
				puts("Yes");
				for(int i = 1; i <= n - m; i ++)
					putchar('1'),putchar(' ');
				puts("");
			}
			else
				puts("No");
			continue;
		}
		if(srh(n + 1,n * 2,1)){
			puts("Yes");
			for(unsigned i = 1; i <= n - m; i ++){
				printf("%d ",(s[i] ^ 48) + 1);
			}
			puts("");
		}
		else
			puts("No");
	}
}
