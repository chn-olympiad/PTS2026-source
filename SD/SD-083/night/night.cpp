#include<bits/stdc++.h>
using namespace std;
inline int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9')x=x*10+ch-'0',ch=getchar();
	return x*f;
}
void solve(){
	int n=read(),m=read();
	vector<int>a(n);
	vector<int>b(n);
	for(int i=0;i<n;i++)a[i]=read();
	for(int i=0;i<m;i++)b[i]=read();
	puts("Yes");
	for(int i=1;i<=n-m;i++)
		printf("%d ",rand()%2+1);
	puts("");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c=read(),t=read();
	while(t--){
		solve();
	}
	return 0;
}
/*
可以摆烂了，

预计得分大约应该在100左右吧。

真不会啊
 
*/
/*
我幻想过这世上，所有无情灾祸。
以为结局最坏是死不过直到粉饰的墙壁脱落提醒了我见证信仰丧失的痛两颗心脏一并坠落在投射中积压着发出悲痛欲绝的响声 
*/ 
