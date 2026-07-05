#include<bits/stdc++.h>
#define LL long long
using namespace std;
inline LL read(){
	LL x=0;
	bool t=0;
	char ch=getchar();
	while(ch<'0'||ch>'9')t|=(ch=='-'),ch=getchar();
	while(ch>='0'&&ch<='9')x=x*10+(ch^48),ch=getchar();
	return t?-x:x;
}
const int N=255;
int cs,T;
int n,m;
int a[N],b[N];
deque<int>q;
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cs=read();
	T=read();
	while(T--){
		n=read();
		m=read();
		for(int i=1;i<=n;i++){
			a[i]=read();
		}
		for(int i=1;i<=m;i++){
			b[i]=read();
		}
		if(n==m){
			bool flg=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i])flg=0;
			}
			if(flg)cout<<"Yes\n\n";
			else cout<<"No\n";
		}else if(m==1){
			int s=0;
			for(int i=1;i<=n;i++){
				s^=a[i];
			}
			if(s==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++){
					printf("1 ");
				}
				cout<<'\n';
			}else{
				cout<<"No\n";
			}
		}else{
			bool flg=0;
			int i;
			for(i=0;i<(1<<(n-m));i++){
				for(int j=1;j<=n;j++)q.push_back(a[j]);
				for(int j=0;j<n-m;j++){
					if((i>>j)&1){
						int x=q.back();
						q.pop_back();
						int y=q.back();
						q.pop_back();
						q.push_front(x^y);
					}else{
						int x=q.front();
						q.pop_front();
						int y=q.front();
						q.pop_front();
						q.push_back(x^y);
					}
				}
				bool f=1;
				int t=1;
				while(!q.empty()){
					if(b[t]!=q.front())f=0;
					t++;
					q.pop_front();
				}
				if(f){
					flg=1;
					break;
				}
			}
			if(flg){
				cout<<"Yes\n";
				for(int j=0;j<n-m;j++){
					cout<<((i>>j)&1)+1<<' ';
				}
				cout<<'\n';
			}else cout<<"No\n";
		}
	}
	return 0;
}