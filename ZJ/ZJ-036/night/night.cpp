#include<bits/stdc++.h>
#define pb push_back
using namespace std;
inline int rd(){
	int x=0,y=1;char c=getchar();
	for(;c<'0'||c>'9';c=getchar())if(c=='-')y=-1;
	for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c^48);
	return x*y;
}
const int N=305;
int n,m,a[N],b[N],c[N],t,C,f[N][N],pre[N];
bool flg;
namespace S1{
	bool chk(){
		deque<int>q;
		for(int i=1;i<=n;i++)q.pb(a[i]);
		for(int i=1;i<=n-m;i++){
			if(c[i]==1){
				int x=q.front(),y;
				q.pop_front();
				y=q.front();
				q.pop_front();
				q.pb(x^y);
			}else{
				int x=q.back(),y;
				q.pop_back();
				y=q.back();
				q.pop_back();
				q.push_front(x^y);
			}
		}
		int p=0;
		for(auto x:q)
			if(b[++p]!=x)return 0;
		return 1;
	}
	void dfs(int step){
		if(flg)return ;
		if(step==n-m+1){
			if(chk()){
				flg=1;
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<c[i]<<' ';
				cout<<'\n';
			}
			return ;
		}
		c[step]=1;dfs(step+1);
		c[step]=2;dfs(step+1);
	}
	void main(){
		dfs(1);
		if(!flg)cout<<"No\n";
	}
}
namespace S2{
	void main(){
		int sum=0;
		for(int i=1;i<=n;i++)sum^=a[i];
		if(sum==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<n;i++)cout<<"1 ";
			cout<<'\n';
		}else{
			cout<<"No\n";
		}
	}
}
namespace S3{
	void main(){
		for(int i=1;i<=n;i++)pre[i]=pre[i-1]^a[i];
		memset(f,0,sizeof f);
		f[n+1][m+1]=1;
		for(int i=n;i;i--){
			for(int j=m;j>=4;j--){
				for(int k=i;k>3;k--){
					if((pre[i]^pre[k-1])==b[j]&&((i-k+1)>3||(i-k+1)==1&&j==4))
						f[k][j]|=f[i+1][j+1];
				}
			}
		}
		if(f[4][4]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++)cout<<2<<' ';
			cout<<'\n';
		}else{
			cout<<"No\n";
		}
	}
}
void sol(){
	n=rd(),m=rd();
	flg=0;
	for(int i=1;i<=n;i++)a[i]=rd();
	for(int i=1;i<=m;i++)b[i]=rd();
	if(C<=2)S1::main();
	else if(m==1)S2::main();
	else if(C>=7)S3::main();
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	C=rd();
	for(t=rd();t--;)sol();
	return 0;
}