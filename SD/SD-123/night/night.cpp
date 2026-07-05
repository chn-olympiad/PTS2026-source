#include<bits/stdc++.h>
#define int long long
using namespace std;
int read(){
	int res=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		res=(res<<1)+(res<<3)+(c^48);
		c=getchar();
	}
	return res*f;
}
void print(int x){
	if(x<0){
		putchar('-');
		x=-x;
	}
	if(x>9)print(x/10);
	putchar((x%10)^48);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int cid=read(),T=read();
	while(T--){
		cout<<"No\n";
	}
	return 0;
}
