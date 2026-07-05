#include<bits/stdc++.h>
#define ll long long
using namespace std;
namespace FastIO{
	template<class T>
	T read(T&x){
		x=0;bool f=false;char ch=getchar();
		while(!isdigit(ch)) f|=!(ch^'-'),ch=getchar();
		while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch&0xF),ch=getchar();
		if(f) x=-x;return x;
	}template<class T>
	void write(T x,char ch=' '){
		if(x<0) putchar('-'),x=-x;
		char c[42];int cnt=0;
		while(x>9) c[cnt++]=x%10+'0',x/=10;c[cnt++]=x+'0';
		while(cnt) putchar(c[--cnt]);putchar(ch);
	}
}
using namespace FastIO;
const int N=3e2+10;
int a[N],b[N],n,m,Tid,T;
deque<int>start;
void work1(){
	int S=0;
	for(int i=1;i<=n;i++) S^=a[i];
	if(S!=b[1]){printf("No\n");return;}
	printf("Yes\n");
	for(int i=1;i<=n-m;i++) putchar('1');
	putchar('\n');
}
void work2(){
	for(int i=1;i<=n;i++){
		if(a[i]!=b[i]){printf("No\n");return;}
	}
	printf("Yes\n\n");
}
bool check(int S){
	deque<int>q;q=start;
	for(int i=0;i<n-m;i++){
		if(!(S&(1<<i))){
			int x=q.back();q.pop_back();
			x^=q.back();q.pop_back();
			q.push_front(x);
		}
		else{
			int x=q.front();q.pop_front();
			x^=q.front();q.pop_front();
			q.push_back(x);
		}
	}
	for(int i=1;i<=m;i++){
		if(q.back()!=b[i]) return false;
		q.pop_back();
	}
	return true;
}
void work3(){
	start.clear();
	for(int i=1;i<=n;i++) start.push_front(a[i]);
	for(int i=0;i<(1<<n-m);i++){
		if(check(i)){
			printf("Yes\n");
			for(int j=0;j<n-m;j++) putchar('1'+(bool)(i&(1<<j))),putchar(' ');
			putchar('\n');
			return;
		}
	}
	printf("No\n");
}
void Sexy_Foxy(){
	read(n),read(m);
	for(int i=1;i<=n;i++) read(a[i]);
	for(int i=1;i<=m;i++) read(b[i]);
	if(m==1) work1();
	else if(n==m) work2();
	else if(n-m<=16) work3();
	else printf("No\n");
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(Tid),read(T);
	while(T--) Sexy_Foxy();
	fclose(stdin);fclose(stdout);
	return 0;
}
