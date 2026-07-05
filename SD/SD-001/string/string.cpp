#include<bits/stdc++.h>

using namespace std;
const int N=55;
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
	freopen("string2.in","r",stdin);
#else
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
#endif
  int c=read(),T=read();
  while(T--){
		init();
		solve();
	}
	return 0;
}

int n,k;
char s[N],t[N];

void init(){
	n=read(),k=read();
	scanf("%s",s);
}

int cmp(int l,int r){
	int i;
	for(i=l;i<min(r,l+n);++i){
		if(t[i]==s[i-l]) continue;
		return t[i]-s[i-l];
	}
	if(r-l==n) return 0;
	else return (i==r)? -1: 1;
}

bool check(int len){
	for(int i=0;i<(1<<len);++i){
		for(int j=0;j<len;++j) t[j]=(i>>j&1)+'0';
		t[len]=0;
		bool flag=false;
		for(int j=0;j<=len-n;++j)
			flag|=cmp(j,j+n)==0;
		if(!flag) continue;
		int cnt=0;
		for(int l=0;l<len;++l)
			for(int r=l+1;r<=len;++r)
				cnt+=cmp(l,r)<0;
		if(cnt==k)
			return puts(t),true;
	}
	return false;
}

void solve(){
	for(int i=n;i<=15;++i)
		if(check(i)) return;
	puts("Impossible");
}

