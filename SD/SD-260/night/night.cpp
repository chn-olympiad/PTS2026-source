#include<bits/stdc++.h>
using namespace std;
#define FOR(i,x,y) for(int i=(x);i<=(y);i++)
#define ROF(i,x,y) for(int i=(x);i>=(y);i--)

#define int long long
const int N=300;
int read(){
	int t=0,f=1;char c=getchar();
	while(c<'0' or c>'9') {if(c=='-') f=-1;c=getchar();}
	while(c>='0' and c<='9'){t=t*10+c-'0';c=getchar();}
	return t*f;
}

int a[N],b[N];

string lis;
deque<int> now;

void print(){
	FOR(i,1,lis.size()){
		putchar(lis[i-1]),putchar(' ');
	}
	putchar('\n');
	return;
}

void solve3(int n,int m){
	//int n=read(),m=read();
	FOR(i,1,n) a[i]=read();
	int bb=read();
	int ans=0;
	FOR(i,1,n) ans^=a[i];
	//print(ans);
	if(ans!=bb) printf("No\n");
	else{
		printf("Yes\n");
		FOR(i,1,n-m) printf("1 ");
		printf("\n");
	}
}

bool check(){
	int i=1;
	for(auto di:now){
		if(di!=b[i]) return false;
		i++;
	}
	return true;
}

bool dfs(int len,int m){
	if(len==m) {
		return check();
	}
	//1
	int a=now.front();now.pop_front();
	int b=now.front();now.pop_front();
	lis.push_back('1');now.push_back(a^b);
	if(dfs(len-1,m)) return 1;
	//re
	now.pop_back();now.push_front(b),now.push_front(a);lis.pop_back();
	//2
	a=now.back();now.pop_back();
	b=now.back();now.pop_back();
	lis.push_back('2');now.push_front(a^b);
	if(dfs(len-1,m)) return 1;
	//re
	now.pop_front();now.push_back(b),now.push_back(a);lis.pop_back();
	return 0;
}

void solve(){
	now.clear();lis.clear();
	memset(a,0,sizeof a);
	memset(b,0,sizeof b);
	int n=read(),m=read();
	if(m==1) {
		solve3(n,m);return;
	}
	FOR(i,1,n) {
		a[i]=read();
		now.push_back(a[i]);	
	}
	FOR(i,1,m) b[i]=read();
	if(dfs(n,m)){
		printf("Yes\n");print();
	}else printf("No\n");
	
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);	
	
	int c=read(),T=read();
	while(T--){
		solve();
	}
	
	fclose(stdin);
	fclose(stdout);
	return 0;
}
