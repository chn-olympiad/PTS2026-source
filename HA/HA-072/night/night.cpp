#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int maxn=253;

int read(){
	int x=0,f=1,ch=getchar();
	while(ch<48||ch>57){
		if(ch==45){
			f=-1;
		}
		ch=getchar();
	}
	while(ch>=48&&ch<=57){
		x=(x<<3)+(x<<1)+(ch^48);
		ch=getchar();
	}
	return x*f;
}

int C,T,a[maxn],b[maxn],n,m;

deque<int>q;

bool check(){
	for(int i=1;i<=m;i++){
		if(q.front()!=b[i]){
			return false;
		}
		q.pop_front();
	}
	return true;
}

void solve1(){
	for(int zt=0;zt<(1<<(n-m));zt++){
		while(!q.empty()){
			q.pop_back();
		}
		for(int i=1;i<=n;i++){
			q.push_back(a[i]);
		}
		for(int i=0;i<n-m;i++){
			if(zt>>i&1){
				int x=q.front();
				q.pop_front();
				int y=q.front();
				q.pop_front();
				q.push_back(x^y);
			}else{
				int x=q.back();
				q.pop_back();
				int y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
		}
		if(check()){
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++){
				if(zt>>i&1){
					cout<<"1 ";
				}else{
					cout<<"2 ";
				}
			}
			cout<<'\n';
			return;
		}
	}
	cout<<"No\n";
	return;
}

void solve2(){
	int sum=0;
	for(int i=1;i<=n;i++){
		sum^=a[i];
	}
	if(sum==b[1]){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++){
			cout<<"1 ";
		}
		cout<<'\n';
	}else{
		cout<<"No\n";
	}
	return;
}

void solve3(){
	
	return;
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=read(),T=read();
	while(T--){
		n=read(),m=read();
		for(int i=1;i<=n;i++){
			a[i]=read();
		}
		for(int i=1;i<=m;i++){
			b[i]=read();
		}
		if(C>=1&&C<=2){
			solve1();
		}else if(C==3){
			solve2();
		}else if(C>=4&&C<=6){
			solve3();
		}
	}
	return 0;
}