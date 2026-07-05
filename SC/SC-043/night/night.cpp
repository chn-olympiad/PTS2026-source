#include<bits/stdc++.h>

using namespace std;

int read() {
	int x=0,f=1;
	char c=0;
	while(!isdigit(c)) {
		if(c=='-') f=-1;
		c=getchar();
	} while(isdigit(c)) {
		x=(x<<1)+(x<<3)+(c-'0');
		c=getchar();
	} return x*f;
}
const int maxn=250+10;

int type,T;
int n,m,a[maxn],b[maxn];
int xor_a,xor_b;
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	type=read(),T=read();
	while(T--) {
		n=read(),m=read(); xor_a=xor_b=0;
		for(int i=1;i<=n;i++) a[i]=read(),xor_a^=a[i];
		for(int i=1;i<=m;i++) b[i]=read(),xor_b^=b[i];
		if(xor_a==xor_b) {
			puts("Yes");
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			puts("");
		}
		else puts("No");
	}
	return 0;
}
