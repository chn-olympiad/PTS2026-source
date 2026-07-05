#include<bits/stdc++.h>
#define ll long long
using namespace std;
mt19937 rd(time(0));
const int N=2e5+5;
int n,m,a[N],b[N];
namespace sub1{
	void main(){
		int s1=0,s2=0;
		for(int i=1;i<=n;i++)s1^=a[i];
		for(int i=1;i<=m;i++)s2^=b[i];
		if(s1!=s2)return puts("No"),void();
		for(int i=1;i<=n-m;i++)printf("%d ",1);
		puts(""); 
	}
}
void solve(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<=m;i++)scanf("%d",&b[i]);
	
	if(m==1)return sub1::main();
	
	int s1=0,s2=0;
	for(int i=1;i<=n;i++)s1^=a[i];
	for(int i=1;i<=m;i++)s2^=b[i];
	if(s1!=s2)return puts("No"),void();
	for(int i=1;i<=n-m;i++)printf("%d ",1);
	puts(""); 
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	scanf("%d%d",&c,&T);
	while(T--)solve();
	return 0;
}

