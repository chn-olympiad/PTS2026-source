#include<bits/stdc++.h>

#define inf 1000000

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

int n,mx,k;
char s[205];
char a[205];
bool fid;

bool check(){
	bool hav = 0;
	for(int i = 1;i+n-1 <= mx;++ i){
		bool fl = 1;
		for(int j = 1;j <= n;++ j)
			if(s[j] != a[i+j-1]){fl = 0;break;}
		if(fl){hav = 1;break;}
	}
	if(!hav) return 0;
	int sum = 0;
	for(int i = 1;i <= mx;++ i){
		for(int j = 1;j <= n&&i+j-1 <= mx;++ j){
			if(a[i+j-1] < s[j]){
				sum += mx-(i+j-1)+1;
				break;
			}
			else if(a[i+j-1] > s[j])
				break;
			else if(j != n) sum++;
		}
	}
	return (sum == k);
}

void dfs(int x){
	if(x > mx){
		if(check()){
			fid = 1;
			for(int i = 1;i <= mx;++ i)
				putchar(a[i]);
			putchar('\n');
		}
		return;
	}
	a[x] = '0';dfs(x+1);
	if(fid) return;
	a[x] = '1';dfs(x+1);
}

int st[2005];
int f[2005][2];

void solve(int i,int b){
	if(f[i][b] <= 2000&&st[f[i][b]] == i){
		int t = f[i][b];
		while(t--) putchar('0');
		return;
	}
	for(int j = 1;j < i;++ j){
		if(!b){
			if(f[i][b] == f[j][0]+f[i-j][0]+1){
				solve(j,0);
				putchar('1');
				solve(i-j,0);
				return;
			}
		}
		else{
			if(f[i][b] == f[j][1]+f[i-j][0]+1){
				solve(j,1);
				putchar('1');
				solve(i-j,0);
				return;
			}
		}
	}
}

void init(){
	fid = 0;
	for(int i = 0;i <= 2003;++ i){
		st[i] = 0;
		f[i][0] = f[i][1] = inf;
	}
}

void qy(){
	
	n = read();k = read();init();
	for(int i = 1;i <= n;++ i)
		cin >> s[i];
	
	if(checkcsd(4,6)){
		if(n == 1){
			puts("Impossible");
			return;
		}
		int m = 0;
		for(int i = 1;;++ i){
			st[i] = st[i-1];
			if(i > n-1) st[i] += n-1;
			else st[i] += i;
			if(st[i] > k){
				m = i;break;
			}
			if(i < n) f[st[i]][0] = i;
			else f[st[i]][1] = i;
		}
		m--;
		if(m < n){
			puts("Impossible");
			return;
		}
		for(int i = 1;i <= k;++ i){
			for(int j = 1;j < i;++ j){
				f[i][0] = min(f[i][0],f[j][0]+f[i-j][0]+1);
				f[i][1] = min(f[i][1],f[j][1]+f[i-j][0]+1);
			}
		}
		solve(k,1);
		putchar('\n');
		return; 
	}
	
	if(checkcsd(1,3)){
		for(int len = 1;len <= 16;++ len){
			mx = len;
			dfs(1);
			if(fid) return;
		}
		puts("Impossible");
		return;
	}
	
	if(checkcsd(7,9)){
		if(k < n-1){
			puts("Impossible");
			return;
		}
	}
	
	for(int len = 1;len <= 25;++ len){
		mx = len;
		dfs(1);
		if(fid) return;
	}
	puts("Impossible");
	
	return;
	
}

signed main(){
	
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	ceshidian = read();
	int _ = read();
	while(_--) qy();
	
	return 0;
	
}
//30pts
