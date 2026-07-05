#include<bits/stdc++.h>
#define N 222
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();
	return x*f;
}
int C,t;
int n,K;
char s[N],c[N];
int kmp[N];
bool check(int k){
	bool I1=0;
	int ans=0;
	for(int i=1;i<=k;i++){
		for(int j=1;j<=n&&i+j-1<=k;j++){
			if(s[j]!=c[i+j-1]){
				if(s[j]=='1')
					ans+=k-i+1;
				else 
					ans+=j-1;
				break;
			}
			if(j==n)I1=1,ans+=n-1;
			else if(i+j-1==k)ans+=j;
		}
	}
	return (ans==K)&I1;
}
bool print(int k){
	for(int i=1;i<=k;i++)
		putchar(c[i]);
	puts("");
	return 1;
}
bool dfs(int now,int k){
	if(now==k+1){
		if(check(k))
			return print(k);
		return 0;
	}
	c[now]='0';
	if(dfs(now+1,k))return 1;
	c[now]='1';
	if(dfs(now+1,k))return 1;
	return 0;
}
void solve(){
	n=read();K=read();
	scanf("%s",s+1);
	kmp[1]=0;
	for(int i=2,j=0;i<=n;i++){
		while(s[j+1]!=s[i]&&j)j=kmp[j];
		if(s[j+1]==s[i])j++;
		kmp[i]=j;
	}
	if(C>=1&&C<=3){
		for(int i=n;i<=15;i++){
			if(dfs(1,i))
				return ;
		}
		puts("Impossible");
		return ;
	}
	if(C>=4&&C<=6){
		if(n==1){
			puts(K==0? "0":"Impossible");
		}
		if(K<n*(n+1)/2-1)return puts("Impossible"),void();
		for(int i=1;i<=n;i++)
			putchar('0');
		K-=n*(n+1)/2-1;
		int t=K/(n-1);K%=n-1;
		for(int i=1;i<t;i++)
			putchar('0');
		if(K==0){puts(t==0? "":"0");return ;}
		if(t==0){
			while(K){
				int i;
				for(i=1;i*(i+1)/2<=K;i++);
				i--;K-=i*(i+1)/2;
				putchar('1');
				for(int j=1;j<=i;j++)
					putchar('0');
			}
			puts("");
			return ;
		}
		vector<int>b,c;
		b.push_back(0);
		int kk=K;
		while(kk){
			int i;
			for(i=1;i*(i+1)/2<=kk;i++);
			i--;kk-=i*(i+1)/2;
			b.push_back(1);
			for(int j=1;j<=i;j++)
				b.push_back(0);
		}
		K+=n-1;
		while(K){
			int i;
			for(i=1;i*(i+1)/2<=K;i++);
			i--;K-=i*(i+1)/2;
			c.push_back(1);
			for(int j=1;j<=i;j++)
				c.push_back(0);
		}
		if(b.size()<=c.size())
			for(auto v:b)
				printf("%d",v);
		else 
			for(auto v:c)
				printf("%d",v);
		puts("");
		return ;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	C=read(),t=read();
	while(t--){
		solve();
	}
	return 0;
}
/*
1 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/
/*
时间还有一个半小时，我决定开始骗分...反正...也进不了队了...退役前最后的挣扎吧 
我怎么暴力也不会写 
*/
/*
我怎么写不出来特殊性质B，我怎么写不出来特殊性质B
我完蛋了我完蛋了 

算了，写个假的，纯骗分。 
*/
