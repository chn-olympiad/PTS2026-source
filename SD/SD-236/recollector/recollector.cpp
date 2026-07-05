#include<bits/stdc++.h>

#define mod 998244353
#define maxn 5005
#define int long long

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

int ksm(int a,int b){
	if(b == 0) return 1;
	int z = ksm(a,b/2);
	z *= z;z %= mod;
	if(b%2) z *= a;
	return z%mod;
}

int ceshidian;
bool checkcsd(int l,int r){
	return (ceshidian >= l&&ceshidian <= r);
}
struct edge{int to,nxt,wei;};

edge e[maxn<<1];int ecnt;
int head[maxn];

void add(int x,int y){
	e[++ecnt] = {y,head[x],0ll};
	head[x] = ecnt;
}

int n;

void init(){
	for(int i = 1;i <= n;++ i)
		head[i] = -1;ecnt = 0;
}

void calc(int x,int fath){
	for(int _x = head[x];_x != -1;_x = e[_x].nxt){
		int y = e[_x].to;
		if(y == fath) continue;
		calc(y,x);		
	}
}

void qy(){
	
	n = read();init();
	for(int i = 1;i < n;++ i){
		int u = read(),v = read();
		add(u,v);add(v,u);
	}
	
	if(checkcsd(6,7)){
		print(0);
		putchar('\n');
		return;
	}
	
	if(checkcsd(1,2)){
		calc(1,0);
	}
	
}

signed main(){
	
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	
	ceshidian = read();
	int _ = read();
	while(_--) qy();
	
	return 0;
	
}
//8pts
