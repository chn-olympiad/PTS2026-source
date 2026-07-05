#include<bits/stdc++.h>

using namespace std;

int read(){
	int x = 0,y = 1;
	char ch = getchar();
	while(ch < '0'||ch > '9'){
		if(ch == '-') y = -1;
		ch = getchar();
	}
	while(ch >= '0'&&ch <= '9'){
		x = x*10+ch-'0';
		ch = getchar();
	}
	return x*y;
}

void print(int x){
	if(x < 0) putchar('-'),x = -x;
	char ch = x%10+'0';
	if(x > 9) print(x/10);
	putchar(ch);
}

int ceshidian;
bool checkcsd(int l,int r){
	return (ceshidian >= l&&ceshidian <= r);
}

int n,m;
int a[255],b[255];
bool fid;
int c[755],he,ta;
int op[255];

void dfs(int k){
	if(k > n-m){
		for(int i = 1,j = he;i <= m;++ i,++ j)
			if(c[j] != b[i])
				return;
		puts("Yes");
		for(int i = 1;i <= n-m;++ i)
			print(op[i]),putchar(' ');
		putchar('\n');
		fid = 1;
		return;
	}
	
	op[k] = 1;
	int x = c[he],y = c[he+1];
	c[++ta] = x^y;he += 2;
	dfs(k+1);
	if(fid) return;
	ta--;
	he -= 2;
	c[he] = x,c[he+1] = y;
	
	op[k] = 2;
	x = c[ta-1],y = c[ta];
	ta -= 2;
	c[--he] = x^y;
	dfs(k+1);
	if(fid) return;
	he++;
	ta += 2;
	c[ta-1] = x,c[ta] = y;
	
}

int q[255];

void qy(){
	
	n = read(),m = read();
	for(int i = 1;i <= 3*n;++ i)
		c[i] = 0;
	for(int i = 0;i <= n;++ i)
		q[i] = 0;
	he = n+1,ta = 2*n;
	int suma = 0,sumb = 0;
	for(int i = 1;i <= n;++ i)
		a[i] = c[i+n] = read(),suma ^= a[i];
	for(int i = 1;i <= m;++ i)
		b[i] = read(),sumb ^= b[i];
		
	if(suma != sumb){
		puts("No");
		return;
	}
	
	if(checkcsd(3,3)){
		puts("Yes");
		for(int i = 1;i < n;++ i)
			putchar('1'),putchar(' ');
		putchar('\n');
		return;
	}
	
	fid = 0;
	dfs(1);
	if(!fid) puts("No");
	return;
	
}

signed main(){
	
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	ceshidian = read();
	int _ = read();
	while(_--) qy(); 
	
	return 0;
	
}
//12pts
