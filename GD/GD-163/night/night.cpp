#include<bits/stdc++.h>
using namespace std;
const int maxn=255;
int D,T;

int n,m,a[maxn],b[maxn];

int check(int stat){
	deque<int> dq;
	for(int i=1;i<=n;++i)dq.push_back(a[i]);
	for(int i=0;i<(n-m);++i){
		if((stat>>i)&1){
			int x=dq.back();
			dq.pop_back();
			x^=dq.back(),dq.pop_back();
			dq.push_front(x);
		}else{
			int x=dq.front();
			dq.pop_front();
			x^=dq.front(),dq.pop_front();
			dq.push_back(x);
		}
	}
	for(int i=1;i<=m;++i){
		if(b[i]!=dq.front())return 0;
		dq.pop_front();
	}
	return 1;
}

void solve(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;++i)scanf("%d",&a[i]);
	for(int i=1;i<=m;++i)scanf("%d",&b[i]);
	for(int i=0;i<(1<<n-m);++i){
		if(check(i)){
			puts("Yes");
			for(int j=0;j<n-m;++j){
				if(1&(i>>j))putchar('2');
				else putchar('1');
				putchar(' ');
			}puts("");
			return;
		}
	}
	puts("No");
}


int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&D,&T);
	while(T--)solve();
}

