#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <queue>
#include <vector>
using namespace std;
int read(){
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
const int N = 1e6+5;
int C,T;
int n,m,a[N],b[N],c[N];
deque<int>q;
bool chk(int x){
	while(!q.empty()){
		q.pop_front();
	}
	for(int i=1;i<=n;i++){
		q.push_back(a[i]);
	}
	for(int i=1;i<=n-m;i++){
		if((x>>(i-1))&1){
			int res = q.front();q.pop_front();
			res^=q.front();q.pop_front();
			q.push_back(res);
		}else{
			int res = q.back();q.pop_back();
			res^=q.back();q.pop_back();
			q.push_front(res);
		}
	}
	for(int i=1;i<=m;i++){
		c[i] = q.front();q.pop_front();
	}
	for(int i=1;i<=m;i++){
		if(c[i]!=b[i]){
			return false;
		}
	}
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++){
		if((x>>(i-1))&1){
			cout<<1<<" ";
		}else{
			cout<<2<<" ";
		}
	}
	cout<<"\n";
	return true;
}
void init1(){
	
	int mi = (1<<(n-m));
	for(int i=0;i<mi;i++){
		if(chk(i)){
			return;
		}
	}
	cout<<"No\n";
}
void init2(){
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++){
		cout<<1<<" ";
	}
	cout<<"\n";
}
void init(){
	n = read();m = read();
	int sa = 0,sb = 0;
	for(int i=1;i<=n;i++){
		a[i] = read();
		sa^=a[i];
	}
	for(int i=1;i<=m;i++){
		b[i] = read();
		sb^=b[i];
	}
	if(sa!=sb){
		cout<<"No\n";
		return;
	}
	if(C<=2){
		init1();
	}else{
		init2();
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C = read();T = read();
	while(T--){
		init();
	}
	return 0;
}

