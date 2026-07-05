#include<bits/stdc++.h>
using namespace std;
#define gc getchar
typedef long long ll;
typedef __int128 lll;
bool __(char ch){return ch>='0'&&ch<='9';}
template<class T> inline void read(T &x){
	x=0;bool sgn=0;char ch=gc();
	while(!__(ch)&&ch!=EOF)sgn|=(ch=='-'),ch=gc();
	while(__(ch))x=(x*10)+(ch^48),ch=gc();
	if(sgn==1)x=-x;
}
template<class T,class ...T1> inline void read(T &x,T1 &...x1){
	read(x);
	read(x1...);
}
int cck=0,m,n,a[20],b[20];
void dfs(int l,int r){
	if(l==0)return;
	if(r-l+1==m){
		int ck=0;
		for(int i=l;i<=r;i++){
			if(a[i]!=b[i-l+1])ck=-1;
		}
		if(ck==0){
			cout<<"Yes"<<endl;
			cck=1;
			return;
		}
	}
	int t=a[r+1];
	a[r+1]=a[l]^a[l+1];
	dfs(l+2,r+1);
	a[r+1]=t;
	t=a[l-1];
	a[l-1]=a[r+1]^a[r];
	dfs(l-1,r-2);
	a[l-1]=t;
}
void solve(){
	read(n,m);
	for(int i=n+1;i<=2*n;i++)read(a[i]);
	for(int i=1;i<=m;i++)read(b[i]);
	dfs(n+1,2*n);
	if(cck==0){
		puts("No");
		return;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;read(c,t);
	while(t--)solve();
	return 0;
}

