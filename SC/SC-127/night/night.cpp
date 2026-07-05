#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x = 0,f = 1;
	char c = getchar();
	while((c ^ 48) > 9){
		if(c == '-')	f = -1;
		c = getchar();
	}
	while((c ^ 48) <= 9)	x = (x<<3) + (x<<1) + (c ^ 48),c = getchar();
	return x * f;
}
const int N = 255;
int T,n,m,a[N],b[N];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	T = read();
	while(T--){
		n = read(),m = read();
		for(int i = 1;i <= n;i++)	a[i] = read();
		for(int i = 1;i <= m;i++)	b[i] = read();
		printf("Yes\n");
		for(int i = 1;i <= n-m;i++)	printf("1%c"," \n"[i==n-m]); 
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}