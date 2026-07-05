#include<bits/stdc++.h>
using namespace std;
#define ll long long
ll in(){
	ll x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9')f=(c=='-')?(-1):(f),c=getchar();
	while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
	return x*f;
} 
void out(ll x){
	if(x<0)putchar('-'),x=-x;
	if(x>9)out(x/10);
	putchar((x%10)^48);
}
const ll N=200;
int n,k,t;
char s[N];
int main(){

	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=in();t=in();
	while(t--){
		n=in();k=in();
		if(4<=c&&c<=6){
			scanf("%s",s+1);
			if(k!=0){
				printf("Impossible\n");
			}else{
				for(int i=1;i<=n;i++)putchar('0');
				puts("");
			}
		}
	}
	return 0;
}

