#include<bits/stdc++.h>
#define ll long long
using namespace std;

inline int read(){
	int s=0,k=1;
	char c=getchar();
	while(c>'9'||c<'0'){
		if(c=='-') k=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		s=(s<<3)+(s<<1)+(c^48);
		c=getchar();
	}
	return s*k;
}

const int N=255;
int n,m,a[N],b[N],ID;

namespace subtask1{
	int c[N],id[N];
	
	bool check(int len){
		deque<int>q;
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int i=1;i<=len;i++){
			int x=id[i];
			if(x==1){
				int a=q.front();
				q.pop_front();
				int b=q.front();
				q.pop_front();
				q.push_back(a^b);
			}
			else{
				int a=q.back();
				q.pop_back();
				int b=q.back();
				q.pop_back();
				q.push_front(a^b);
			}
		}
		for(int i=1;i<=m;i++)
			if(q[i-1]!=b[i]) return 0;
		return 1;
	}
	
	void solve(){
		int len=n-m;
		for(int s=0;s<1<<len;s++){
			for(int i=0;i<len;i++)
				id[i+1]=(s>>i&1)+1;
			if(check(len)){
				printf("Yes\n");
				for(int i=1;i<=len;i++) printf("%d ",id[i]);putchar('\n');
				return ;
			}
		}
		printf("No\n");
	}
}

namespace subtask2{
	void solve(){
		int ans=0;
		for(int i=1;i<=n;i++) ans^=a[i];
		if(ans==b[1]){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("1 ");
			putchar('\n');
		}
		else{
			printf("No\n");
		}
	}
}

void solve(){
	n=read();m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int i=1;i<=m;i++) b[i]=read();
	if(n==m){
		bool fl=0;
		for(int i=1;i<=n;i++)
			if(a[i]!=b[i]){
				fl=1;
				break;
			}
		if(fl==0){
			printf("Yes\n\n");
			return ;
		}
		else{
			printf("No\n");
			return ;
		}
	}
	if(n<=16) subtask1::solve();
	else if(m==1) subtask2::solve();
	else{
		if(2*m>=n){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				putchar('1');
				putchar(' ');
			}
			putchar('\n');
		}
		else{
			printf("No\n");
		}
	}
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ID=read();int T=read();
	while(T--) solve();
	return 0;
}

