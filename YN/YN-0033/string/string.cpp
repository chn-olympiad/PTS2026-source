#include<bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll N=205;
const ll K=3005;
const ll MAXN=15;
int C;
int n,k;
char c[N];
ll db[MAXN+5];
ll num;
void init(){
	num=0;
	int now=1;
	for(int i=n;i>=1;i--){
		if(c[i]=='1')num=num+now;
		now<<=1;
	}
	printf("%lld\n",num);
	return;
}
void f(){
	scanf("%d%d",&n,&k);
	scanf("%s",c+1);
	init();
	if(1<=C&&C<=3){
		puts("Impossible");
	}
	else if(4<=C&&C<=6){
		if(k>db[n-1])puts("Impossible");
		else{
			int erst=(int)ceil(log2(k-db[n-1]));
			string ans;
			for(int i=1;i<=erst;i++)ans+='1';
			for(int i=1;i<=n;i++)ans+=c[i];
			cout<<ans;
		}
	}
	else if(7<=C&&C<=9){
		if(k>n-1)puts("Impossible");
		else{
			int erst=(int)ceil(log2(k-n+1));
			string ans;
			for(int i=1;i<=erst;i++)ans+='0';
			for(int i=1;i<=n;i++)ans+=c[i];
			cout<<ans;
		}
	}
	else if(10<=C&&C<=12){
		puts("Impossible");
	}
	else{
		puts("Impossible");
	}
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;
	scanf("%d%d",&C,&T);
	db[0]=1;
	for(int i=1;i<=MAXN;i++){
		db[i]=db[i-1]<<1;
	}
	while(T--){
		f();
	}
	return 0;
}
