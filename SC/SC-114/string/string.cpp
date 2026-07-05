#include<bits/stdc++.h>
using namespace std;

#define Fre(a) freopen(a".in","r",stdin);freopen(a".out","w",stdout);

const int N=210;

int c,T;
int n,k;
char s[N],t[N];

int main(){
	Fre("string");
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d%s",&n,&k,s+1);
		bool f=1;
		for(int i=1;i<=n;++i) f&=(s[i]=='0');
		if(f){
			if(k) puts("Impossible");
			else puts(s+1);
			continue;
		}
		for(int i=n;i<=15;++i){
			for(int S=0;S<(1<<i);++S){
				for(int j=0;j<i;++j)
					if(S>>j&1) t[i-j]='1';
					else t[i-j]='0';
//				puts(t+1);
				bool flag=0;
				for(int j=1;j+n-1<=i;++j)
					for(int k=1;k<=n;++k){
						if(t[j+k-1]!=s[k]) break;
						if(k==n) flag=1;
					}
				int cnt=0;
				for(int j=1;j<=i;++j){
					int k=j;
					while(k<=i&&k-j+1<=n&&t[k]==s[k-j+1]) ++k;
					if(k>i||k-j+1>n||t[k]>s[k-j+1]) cnt+=min(n-1,k-j);
					else cnt+=i-j+1;
//					printf("%d\n",cnt);
				}
				if(flag&&cnt==k){
					f=1;
					puts(t+1);
					break;
				}
			}
			if(f) break;
		}
		if(!f) puts("Impossible");
	}
	
	return 0;
} 