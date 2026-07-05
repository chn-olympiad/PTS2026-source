#include<bits/stdc++.h>
#define MAXN 10004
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
int type,T,n,K;
char s[MAXN];
int a[MAXN],b[MAXN];

struct Solve1{
	bool check(int m){
		for(int i=1;i<=m-n+1;i++){
			bool fl=1;
			for(int j=1;j<=n;j++){
				if(b[i+j-1]!=a[j]){
					fl=0;
					break;
				}
			}
			if(fl) return 1;
		}
		return 0;
	}
	int calc(int m){
		int res=0;
		for(int i=1;i<=m;i++){
			for(int j=i;j<=m;j++){
				if(j-i+1>n) break;
				if(b[j]>a[j-i+1]) break;
				if(b[j]<a[j-i+1]){
					res+=m-j+1;
					break;
				} 
				if(j-i+1<n) res++;
			}
		}
		return res;
	}
	void solve(){
		int Len=0;
		for(int len=n;len<=15;len++){
			for(int sta=0;sta<(1<<len);sta++){
				for(int i=1;i<=len;i++) b[i]=((sta>>(i-1))&1);
				if(check(len)){
					int num=calc(len);
					if(num==K){
						Len=len;
						break;
					}
				}
			}
			if(Len) break;
		}
		if(!Len) puts("Impossible");
		else{
			for(int i=1;i<=Len;i++) printf("%d",b[i]);
			puts("");
		}		
	}
}S1;

struct Solve2{
	vector<int> vec1,vec2;
	int get(int n){
		if(n<1) return 0;
		return n*(n+1)/2;
	}
	int sol1(int K){
		vec1.clear();
		int now=n;
		while(K){
			if(now<n-1){
				if(now+1<=K){
					vec1.push_back(0); 
					K-=now+1;
					now++;
				}else{
					vec1.push_back(1);
					now=0;
				}
			}else{
				if(n-1<=K){
					vec1.push_back(0);
					K-=n-1;
					now++;
				}else{
					vec1.push_back(1);
					now=0;
				}
			}
		}
		return vec1.size();
	}
	int sol2(int K){
		vec2.clear();
		int now=n;
		while(K){
			if(now<n-1){
				if(now+1<=K){
					vec2.push_back(0); 
					K-=now+1;
					now++;
				}else{
					vec2.push_back(1);
					now=0;
				}
			}else{
				if(2*(n-1)<=K){
					vec2.push_back(0);
					K-=n-1;
					now++;
				}else{
					vec2.push_back(1);
					now=0;
				}
			}
		}
		return vec2.size();
	}
	void solve(){
		int tot=get(n-1)+(n-1);
//		printf("tot=%d\n",tot);
		if(tot>K){
			puts("Impossible");
			return;
		}
		for(int i=1;i<=n;i++) putchar('0');
		int len1=sol1(K-tot);
		int len2=sol2(K-tot);
		if(len1<=len2){
			for(auto x:vec1) printf("%d",x);
			puts("");
		}else{
			for(auto x:vec2) printf("%d",x);
			puts("");
		}
	}
}S2;

bool M2;

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int Time=clock();
	type=read();T=read();
	while(T--){
		n=read();K=read();
		scanf("%s",s+1);
		for(int i=1;i<=n;i++) a[i]=s[i]-'0';
		bool flb=1,flc=1;
		for(int i=1;i<=n;i++){
			flb&=(a[i]==0);
			flc&=(a[i]==1);
		}	
		S2.solve();
		if(flb){
			S2.solve();
		}else{
			S1.solve();
		}
	}
	look_time;
	look_memory;
	return 0;
}
