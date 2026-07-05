#include<bits/stdc++.h>
using namespace std;
int n,m,tot=0;
const int N=110;
int a[N],b[N],c[N];
inline int read() {
	int t=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9') {
		if(ch=='-') f=-f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') {
		t=t*10+ch-'0';
		ch=getchar();
	}
	return t*f;
}
inline void write(int x) {
	if(x<0) {putchar('-');x=-x;}
	if(x>=10) write(x/10);
	putchar(char(x%10+'0'));
}
deque<int>dq;
bool dfs(int x) {
	if(x<=m) {
		if(x<m) return 0;
		int cnt=0,flag=1;
		deque<int>dq1;
		while(dq.size()) {
			++cnt;
			if(dq.front()!=b[cnt]) flag=0;
			dq1.push_back(dq.front());
			dq.pop_front();
		}
		while(dq1.size()) {
			dq.push_back(dq1.front());
			dq1.pop_front();
		}
		return flag;
	}
	int xx=dq.front();dq.pop_front();
	int y=dq.front();dq.pop_front();
	dq.push_back(xx^y);
	c[++tot]=1;
	bool flag=dfs(x-1);
	if(flag) return 1;
	tot--;
	dq.pop_back();
	dq.push_front(y);
	dq.push_front(xx);
	xx=dq.back();dq.pop_back();
	y=dq.back();dq.pop_back();
	dq.push_front(xx^y);
	c[++tot]=2;
	flag=dfs(x-1);
	dq.pop_front();
	dq.push_back(y);
	dq.push_back(xx);
	if(flag) return flag;
	tot--;
	return flag;
}
void clear() {
	tot=0;
	while(dq.size()) dq.pop_front();
}
void work() {
	clear();
	n=read();m=read();
	for(int i=1;i<=n;i++) {
		a[i]=read();
		dq.push_back(a[i]);
	}
	for(int j=1;j<=m;j++) {
		b[j]=read();
	}
	if(dfs(n)) {
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++) {
			cout<<c[i]<<" ";
		}
		cout<<endl;
	}
	else {
		cout<<"No"<<endl;
	}
}
signed main() {
	auto fre1=freopen("night.in","r",stdin);
	auto fre2=freopen("night.out","w",stdout);
	int c=read(),t=read();
	while(t--) {
		work();
	}
	return 0;
}