#include<bits/stdc++.h>
//#define int long long
#define pb push_back
#define ls(p) (p<<1)
#define rs(p) ((p<<1)|1)
#define fr first
#define sc second

using namespace std;
typedef pair<int,int> pii;
const int N=1e6+5;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-')  f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch-'0');
		ch=getchar();
	}
	return x*f;
}
int n,m,ans,cnt,p;
int a[255],b[255],c[255];
bool ff=0;
deque<int> q; 
void sol(){
	n=read(),m=read();
	for(int i=1;i<=n;i++)  a[i]=read();
	for(int i=1;i<=m;i++)  b[i]=read();
	if(n==m){
		for(int i=1;i<=n;i++){
			if(a[i]!=b[i]){
				cout<<"No\n";
				return;
			}
		}
		cout<<"Yes\n\n";
		return;
	} 
	p=n-m;
	if(p>=30){
		cout<<"No\n";
		return;
	}
	int qaq=(1<<p);
	for(int s=0;s<qaq;s++){
//		puts("E");
		while(q.size())  q.pop_back();
		for(int i=1;i<=n;i++){
			q.push_back(a[i]);
		}
		for(int i=0;i<p;i++){
			int qwq=(s>>i)&1;
			int x=0;
			if(qwq==1){
				x=q.back();
				q.pop_back();
				x^=q.back();
				q.pop_back();
				q.push_front(x);
			}
			else{
				x=q.front();
				q.pop_front();
				x^=q.front();
				q.pop_front();
				q.push_back(x);
			}
		}
		bool f=0;
		for(int i=1;i<=m;i++){
			int x=q.front();
			q.pop_front();
			if(x!=b[i]){
				f=1;
				break;
			}
		}
		if(!f){
			cout<<"Yes\n";
			for(int i=0;i<p;i++){
				int qwq=(s>>i)&1;
				qwq++;
				cout<<qwq<<" ";	
			}
			cout<<'\n';
			return;
		}
	} 
	cout<<"No\n";
}
void xzh(){
	n=read(),m=read();
	int x=0,y=0;
	for(int i=1;i<=n;i++){
		y=read();
		x^=y;
	}
	y=read();
	if(x==y){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++){
			cout<<1<<" ";
		}
		cout<<'\n';
	}
	else{
		cout<<"No\n";
	}
}
bool check(){
	while(q.size()) q.pop_back();
	for(int i=1;i<=n;i++){
		q.push_back(a[i]);
	}
	for(int i=1;i<=p;i++){
		int x=0;
		if(c[i]==1){
			x=q.front();
			q.pop_front();
			x^=q.front();
			q.pop_front();
			q.push_back(x);
		}
		else{
			x=q.back();
			q.pop_back();
			x^=q.back();
			q.pop_back();
			q.push_front(x);
	    }
	}
	bool f=0;
	for(int i=1;i<=m;i++){
		int x=q.front();
		q.pop_front();
		if(x!=b[i]){
			f=1;
			break;
		}
	}
	if(!f){
		cout<<"Yes\n";
		for(int i=1;i<=p;i++)  cout<<c[i]<<" ";
		cout<<'\n';
		return 1;
	}
	return 0;
}
void dfs(int u,int lst){
	cnt++;
	if(cnt>3900000)  return;
	if(ff)  return;
	if(u==p+1){
		if(lst!=0)  return;
		if(check()){
			ff=1;
		}
		return;
	}
	int v=p-u+1;
	if(v*2<lst)  return;
	if(lst>=2){
		c[u]=1;
		dfs(u+1,lst-2);
	}
	c[u]=2;
	dfs(u+1,lst+1);
}
void xty(){
    n=read(),m=read();
    for(int i=1;i<=n;i++)  a[i]=read();
    for(int i=1;i<=m;i++)  b[i]=read();
    if(n==m){
		for(int i=1;i<=n;i++){
			if(a[i]!=b[i]){
				cout<<"No\n";
				return;
			}
		}
		cout<<"Yes\n\n";
		return;
	} 
	int w=n-m;
	p=w;
//	cout<<w<<'\n'; 
	if(w%3!=0){
		cout<<"No\n";
		return;
	}
	ff=0;
	cnt=0;
	dfs(1,0);
	if(!ff){
		cout<<"No\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C=read(),T=read();
	while(T--){
		if(C<=2){
			sol();
		} 
		else if(C==3){
			xzh();
		}
		else if(C>=7&&C<=11){
			xty();
		} 
		else{
			xty();
		}
	} 
	return 0;
} 
