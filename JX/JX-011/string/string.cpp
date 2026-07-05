#include <bits/stdc++.h>
#define ls p<<1
#define rs p<<1|1
#define il inline
using namespace std;
typedef long long ll;
typedef pair<int,int> PII;
const int SZ=200+5;
const int INF=0x3f;
const int NUM_INF=(1LL<<31)-1;
const int MOD=998244353;
const double EPS=1e-9;

int c,t,n,k,len=1e9,ser[SZ];
char s[SZ],b[10000],ans[10000];

il ll read(){
	ll res=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		res=(res<<3)+(res<<1)+(c^48);
		c=getchar();
	}
	return res*f;
}
il void check(int blen){
	if(blen>=len) return;
	bool flag=0;
	for(int i=1;i+n-1<=blen;i++){
		flag=1;
		for(int j=i;j<=i+n-1;j++)if(b[j]!=s[j-i+1]){
			flag=0;
			break;
		}
		if(flag) break;
	}
	if(!flag) return;
	//if(blen==2){
	//	for(int i=1;i<=blen;i++) putchar(b[i]);
	//	puts("");
	//}
	int cnt=0;
	for(int i=1;i<=blen;i++){
		for(int j=i;j<=min(i+n-1,blen);j++){
			if(b[j]>s[j-i+1]) break;
			else if(b[j]<s[j-i+1]){
				cnt+=blen-j+1;
				break;
			}
			else if(j!=i+n-1) cnt++;
			if(cnt>k) return;
		}
	}
	//for(int i=1;i<=blen;i++) putchar(b[i]);
	//printf("\ncnt=%d\n",cnt);
	if(cnt==k&&blen<len){
		len=blen;
		for(int i=1;i<=blen;i++) ans[i]=b[i];
	}
}
il void dfs0(int x){
	if(x>n&&x<=16) check(x-1);
	if(x>15||x>len) return;
	b[x]='0';
	dfs0(x+1);
	b[x]='1';
	dfs0(x+1);
}
il void solve0(){
	while(t--){
		n=read();k=read();
		scanf("%s",s+1);
		len=1e9;
		dfs0(1);
		if(len==1e9) puts("Impossible");
		else{
			for(int i=1;i<=len;i++) putchar(ans[i]);
			puts("");
		}
	}
}
il void solve1(){
	for(int i=1;i<=70;i++) ser[i]=(1+i)*i/2;
	while(t--){
		n=read();k=read();
		scanf("%s",s+1);
		if(ser[n]-1>k||(k>0&&n==1)){
			puts("Impossible");
			continue;
		}
		if(n==1){
			puts("0");
			continue;
		}
		for(int i=1;i<=n;i++) ans[i]=s[i],b[i]=s[i];
		int nee=k-(ser[n]-1);
		len=1e9;
		int len1=n;
		while(nee>=n-1){
			int now=nee,len2=len1;
			for(int i=n-1;i>=1&&now;i--){
				while(now>=ser[i]){
					now-=ser[i];
					b[++len2]='1';
					for(int j=1;j<=i;j++) b[++len2]='0';
				}
			}
			if(len2<len){
				len=len2;
				for(int i=1;i<=len;i++) ans[i]=b[i];
			}
			nee-=n-1,b[++len1]='0';
		}
		for(int i=n-1;i>=1&&nee;i--){
			while(nee>=ser[i]){
				nee-=ser[i];
				b[++len1]='1';
				for(int j=1;j<=i;j++) b[++len1]='0';
			}
		}
		if(len1<len){
			len=len1;
			for(int i=1;i<=len;i++) ans[i]=b[i];
		}
		for(int i=1;i<=len;i++) putchar(ans[i]);
		puts("");
	}
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read();t=read();
	if(c<=3) solve0();
	else if(c<=6) solve1();
	else solve0();
	return 0;
}
