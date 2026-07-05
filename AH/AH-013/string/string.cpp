#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
const int N=200;
int n,k;
char s[N+5],t[20];
int calc(char *s,char *t){
	int cnt=0,n=strlen(s),m=strlen(t);
	for(int i=0;i<n;++i){
		if(strcmp(s+i,t)<0)cnt+=n-i;
		else{
			for(int j=0;j<m-1&&i+j<n;++j)
				if(s[i+j]<=t[j])++cnt;
				else break;
		}
	}
	return cnt;
}
bool check(char *s,char *t){
	for(int i=0;s[i];++i)
		for(int j=0;s[i+j]==t[j];++j){
			if(!t[j+1])return 1;
		}
	return 0;
}
bool flag;
void dfs(int cur){
	if(flag)return;
	if(!cur){
		if(check(t+1,s+1)&&calc(t+1,s+1)==k){
			flag=1;
			puts(t+1);	
		}
		return;
	}
	t[cur]='0';
	dfs(cur-1);
	t[cur]='1';
	dfs(cur-1);
}
void solve(int k){
	if(!k)return;
	putchar('1');
	for(int i=1;;++i)
		if((i+1)*(i+2)/2>k){
			for(int j=0;j<i;++j)putchar('0');
			solve(k-i*(i+1)/2);
			return;
		}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C,T;scanf("%d%d",&C,&T);
	while(T--){
		scanf("%d%d%s",&n,&k,s+1);
		if(C<=3){
			flag=0;
			for(int i=n;i<=15;++i){
				memset(t,0,sizeof t);
				dfs(i);
				if(flag)break;
			}
			if(!flag)puts("Impossible");
			continue;
		}
		if(4<=C&&C<=6){
			if(k<(n-1)*(n+2)/2)puts("Impossible");
			else{
				for(int m=n;;++m){
					if((n-1)*(2*(m+1)-n+2)/2>k){
						for(int i=0;i<m;++i)putchar('0');
						solve(k-(n-1)*(2*m-n+2));
					}
				}
				putchar('\n');
			}
			continue;
		}
	}
	return 0;
}
