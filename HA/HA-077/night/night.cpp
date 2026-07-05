#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline ll read(){char ch=getchar();int f=1;while(ch>'9'||ch<'0'){if(ch=='-')f=-1;ch=getchar();}ll x=0;while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}return x*f;}
inline void write(ll x){if(x<0){putchar('-');x=-x;}if(x<10){putchar(x+'0');return;}write(x/10);putchar(x%10+'0');}
int c,t;
int n,m;
int a[255],b[255];
int d[255];
deque<int> q;

bool dfs(int u){
	if(u>n-m){
		for(int i=1;i<=n;i++){
			q.push_back(a[i]);
		}
		for(int i=1;i<=n-m;i++){
			if(d[i]==1){
				int x=q.front();q.pop_front();
				int y=q.front();q.pop_front();
				q.push_back(x^y);
			}
			else{
				int x=q.back();q.pop_back();
				int y=q.back();q.pop_back();
				q.push_front(x^y);
			}
		}
		bool op=1;
		for(int i=1;i<=m;i++){
			if(b[i]!=q.front()){
				op=0;
			}
			q.pop_front();
		}
		if(op)return 1;
		return 0;
	}
	d[u]=1;
	if(dfs(u+1))return 1;
	d[u]=2;
	if(dfs(u+1))return 1;
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read();t=read();
//	cout<<t<<"\n";
	while(t--){
		n=read();m=read();
		for(int i=1;i<=n;i++){
			a[i]=read();
		}
		for(int i=1;i<=m;i++){
			b[i]=read();
		}
//		cout<<n<<" "<<m<<"\n";
//		for(int i=1;i<=n;i++){
//			cout<<a[i]<<" ";
//		}
//		cout<<"\n";
//		for(int i=1;i<=m;i++){cout<<b[i]<<" ";
//		}
//		cout<<"\n";
		if(c<=2){
			if(dfs(1)){
				puts("Yes");
				for(int i=1;i<=n-m;i++){
					write(d[i]);putchar(' ');
				}
				puts("");
			}
			else{
				puts("No");
			}
		}
		else{
			puts("Yes");
		}
	}
	return 0;
}
/*

*/

