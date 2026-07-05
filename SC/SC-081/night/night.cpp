#include<bits/stdc++.h>
#define ll long long 
using namespace std;
inline int read(){
	int x=0,f=1; char c=0;
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		x=(x<<3)+(x<<1)+(c-'0');
		c=getchar();
	}
	return x*f;
}
const int N=3010;
int n,m;
int a[N],b[N];
deque<int> q;
inline void Solve(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
	if(n==m){
		for(int i=1;i<=n;i++) if(a[i]!=b[i]){
			puts("No");
			return;
		}
		puts("Yes");
		puts("");
		return;
	}
	if(n>16 && m==1){
		int x=0;
		for(int i=1;i<=n;i++) x^=a[i];
		if(x==b[1]){
			puts("Yes");
			for(int i=1;i<=n-m;i++) printf("1 ");
			puts("");
		}
		else puts("No");
		return;
	}
	for(int S=0;S<=(1<<(n-m))-1;S++){
		q.clear();
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int i=1;i<=n-m;i++){
			if((S>>(i-1))&1){
				int x=q.back();
				q.pop_back();
				int y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
			else{
				int x=q.front();
				q.pop_front();
				int y=q.front();
				q.pop_front();
				q.push_back(x^y);
			}
		}
		bool flag=true;
		for(int i=1;i<=m;i++){
			if(b[i]!=q.front()){
				flag=false;
				break;
			}
			q.pop_front();
		}
		if(flag){
			puts("Yes");
			for(int i=1;i<=n-m;i++)
				if((S>>(i-1))&1) printf("2 ");
				else printf("1 ");
			puts("");
			return;
		}
	}
	puts("No");
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),t=read();
	while(t--) Solve();
	return 0;
}