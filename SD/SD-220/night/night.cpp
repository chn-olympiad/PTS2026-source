#include<bits/stdc++.h>
#define MAXN 505
#define mod
#define look_time cerr<<(clock()-Time)*1.0/CLOCKS_PER_SEC<<"\n"
#define look_memory cerr<<abs(&M2-&M1)/1024.0/1024.0<<"\n"
using namespace std;

inline int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0' || c>'9'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0' && c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*f;
}

bool M1;
int type,T,n,m;
int a[MAXN],b[MAXN];

struct Solve1{
	int t[MAXN];
	bool check(int l,int r){
		for(int i=1;i<=m;i++){
			if(b[i]!=t[l+i-1]) return 0;
		}
		return 1;
	}
	void solve(){
//		if(n==m){
//			for(int i=1;i<=n;i++) t[i]=a[i];
//			if(check(1,n)) puts("Yes\n");
//			else puts("No\n");
//		}
		bool fl=0;
		for(int s=0;s<(1<<(n-m));s++){
			for(int i=1;i<=n;i++) t[n+i]=a[i];
			int l=n+1,r=2*n;
			for(int i=0;i<n-m;i++){
				if(s&(1<<i)){
					int x=t[r],y=t[r-1];
					r-=2;
					t[--l]=x^y;
				}else{
					int x=t[l],y=t[l+1];
					l+=2;
					t[++r]=x^y;
				}
			}
			if(check(l,r)){
				fl=1;
				puts("Yes");
				for(int i=0;i<n-m;i++){
					if(s&(1<<i)) printf("2 ");
					else printf("1 ");
				}
				puts("");
				break;
			}
		}
		if(!fl){
			puts("No");
		}
	}
}S1;

struct Solve2{
	void solve(){
		int sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		if(sum==b[1]){
			puts("Yes");
			for(int i=1;i<n;i++) printf("1 ");
			puts("");
		}else{
			puts("No");
		}
	}
}S2;

bool M2;

signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int Time=clock();
	type=read();T=read();
	while(T--){
		n=read();m=read();
		for(int i=1;i<=n;i++) a[i]=read();
		for(int i=1;i<=m;i++) b[i]=read();
		if(n<=16){
			S1.solve();
		}else if(m==1){
			S2.solve();
		}
	}
	look_time;
	look_memory;
	return 0;
}
