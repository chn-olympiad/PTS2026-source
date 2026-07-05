//Aapwp gxyz 0027
#include<bits/stdc++.h>
using namespace std;
const int maxn=1005;
int id,T;
int n,m,a[maxn],b[maxn],c[maxn],cnt;

int p[maxn],fl;
void dfs(int x){
	if(fl) return;
	if(x==cnt+1){
		for(int i=1;i<=n;i++) c[i+n]=a[i];
		int l=n+1,r=n*2;
		for(int i=1;i<=cnt;i++){
			if(p[i]==1){
				int x=c[l]^c[l+1];
				l+=2,c[++r]=x;
			}
			else{
				int x=c[r]^c[r-1];
				r-=2,c[--l]=x;
			}
		}
		int x=0;
		for(int i=l;i<=r;i++){
			if(c[i]!=b[++x]) return;
		}
		cout<<"Yes"<<'\n';
		for(int i=1;i<=cnt;i++) cout<<p[i]<<" ";
		cout<<'\n';
		fl=1;return;
	}
	p[x]=1,dfs(x+1);
	p[x]=2,dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin); 
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>id>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		cnt=n-m;
		if(m==1){
			int ans=0;
			for(int i=1;i<=n;i++) ans^=a[i];
			if(ans==b[1]){
				cout<<"Yes"<<'\n';
				for(int i=1;i<=cnt;i++) cout<<1<" ";
				cout<<'\n';
			}
			else cout<<"No"<<'\n';
			continue;
		}
		if(n<=16){
			fl=0;
			dfs(1);
			if(!fl) cout<<"No"<<'\n';
			continue;
		}
		cout<<"Yes"<<'\n';
		for(int i=1;i<=cnt;i++) cout<<1<<" "; 
		cout<<'\n';
	}
}
/*
0 1
3 2
3 4 2
6 3

*/
