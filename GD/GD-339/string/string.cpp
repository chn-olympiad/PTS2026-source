#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,k;
namespace sub3{
	const int N=20;
	char s[N];
	bool cmp(int x,int y,int n,int m){
		for(int i=0;i<min(n,m);i++){
			int a=x>>(n-i-1)&1,b=y>>(m-i-1)&1;
			if(a!=b)return a<b;
		}
		return n<m;
	}
	int main(){
		while(t--){
			scanf("%lld%lld%s",&n,&k,s);
			int x=0;
			for(int i=0;i<n;i++)x<<=1,x+=s[i]-'0';
			bool p=0;
			for(int l=n;l<=15;l++){
				for(int i=0;i<1<<l;i++){
					bool f=0;
					for(int j=0;j<=l-n;j++)if(((x<<j)|i)==i)f=1;
					if(!f)continue;
					int c=0;
					for(int j=0;j<l;j++)for(int k=j;k<l;k++)c+=cmp((i&((1<<(l-j))-1))>>(l-k-1),x,k-j+1,n);
					if(c==k){
						printf("%lld\n",l);
						for(int j=0;j<l;j++)printf("%lld",i>>(l-j-1)&1);
						puts("");
						p=1;break;
					}
				}
				if(p)break;
			}
			if(!p)puts("Impossible");
		}
		return 0;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&c,&t);
	if(c<=3)sub3::main();
}
