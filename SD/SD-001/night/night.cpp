#include<bits/stdc++.h>

using namespace std;
const int N=20;
int read(){
	int sum=0,fg=1;
	char c=getchar();
	while(c<'0'||'9'<c){
		if(c=='-') fg=-1;
		c=getchar();
	}
	while('0'<=c&&c<='9'){
		sum=sum*10+c-'0';
		c=getchar();
	}
	return sum*fg;
}

void init();
void solve();

int main(){
#ifdef LOCAL
	freopen("night2.in","r",stdin);
#else
	freopen("night.in","r",stdin);
#endif
	freopen("night.out","w",stdout);
	int c=read(),T=read();
	while(T--){
		init();
		solve();
	}
	return 0;
}

int n,m,a[N],b[N];

void init(){
	n=read(),m=read();
	for(int i=1;i<=n;++i) a[i]=read();
	for(int i=1;i<=m;++i) b[i]=read();
}

bool check(int s){
	deque<int> q;
	for(int i=1;i<=n;++i) q.push_back(a[i]);
	for(int i=0;i<n-m;++i)
		if(s>>i&1){
			int c=q.back();
			q.pop_back();
			c^=q.back();
			q.pop_back();
			q.push_front(c);
		} else{
			int c=q.front();
			q.pop_front();
			c^=q.front();
			q.pop_front();
			q.push_back(c);
		}
	for(int i=1;i<=m;++i){
		int c=q.front();
		if(c^b[i]) return false;
		q.pop_front();
	}
	puts("Yes");
	for(int i=0;i<n-m;++i) printf("%d ",(s>>i&1)+1);
	return puts(""),true;
}

void solve(){
	if(m==1){
		int c=0;
		for(int i=1;i<=n;++i) c^=a[i];
		if(c^b[1]) puts("No");
		else{
			puts("Yes");
			for(int i=0;i<n-m;++i) printf("1 ");
			puts(""); 
		}
	} else{
		for(int i=0;i<(1<<n-m);++i)
			if(check(i)) return;
		puts("No");
	}
}

