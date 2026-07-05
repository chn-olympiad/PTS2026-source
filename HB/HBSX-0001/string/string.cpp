#include<bits/stdc++.h>
using namespace std;

int Tid,T,n,K,m;
int s[2010];
char st[2010];
namespace Sub1{
	int a[20];
	void solve(){
		int Tag=0;
		for(int m=1;m<=15;++m){
			for(int S=0;S<(1<<m);++S){
				int sum=0,tag=0;
				for(int i=1;i<=m;++i) a[i]=(S>>(i-1)&1);
				for(int i=1;i<=m;++i){
					int j=0;
					while(i+j<=m&&j+1<=n&&s[j+1]==a[i+j]) ++j;
					if(j==n) sum+=n-1,tag=1;
					else if(a[i+j]<s[j+1]) sum+=m-i+1;
					else sum+=j;
				}
				if(sum==K&&tag){
					Tag=1;
					for(int i=1;i<=m;++i) printf("%d",a[i]);
					printf("\n");
				}
				if(Tag) break;
			}
			if(Tag) break;
		}
		if(!Tag) printf("Impossible\n");
		return;
	}
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	scanf("%d%d",&Tid,&T);
	while(T--){
		scanf("%d%d",&n,&K);
		scanf("%s",st+1);
		for(int i=1;i<=n;++i) s[i]=(st[i]-'0');
		Sub1::solve();
	}

	return 0;
}