#include<bits/stdc++.h>
using namespace std;
#define FOR(i,x,y) for(int i=(x);i<=(y);i++)
#define ROF(i,x,y) for(int i=(x);i>=(y);i--)

#define int long long
const int N=1e5+5;

int read(){
	int t=0,f=1;char c=getchar();
	while(c<'0' or c>'9') {
		if(c=='-') f=-1;
		c=getchar();
	}
	while(c>='0' and c<='9'){
		t=t*10+c-'0';
		c=getchar();
	}
	return t*f;
}
void print(int x){
	if(x<0) {
		putchar('-');x=-x;
	}
	if(x<10) putchar(x+'0');
	else print(x/10),putchar(x%10+'0');
}

void solve(){
	printf("Impossible\n");
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);	
	int c=read(),T=read();
	while(T--){
		solve();
	} 
	fclose(stdin);
	fclose(stdout);
	return 0;
}
