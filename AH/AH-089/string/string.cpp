#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,T;
int n,k;
int f[3005],f2[3005];
string s,x;
bool fd;
void dfs(int id,int m){
	if(fd)return;
	if(id>m){
		for(int i=0;i<=m;i++){
			string y;
			y=' '+x.substr(0,i)+s+x.substr(i,m-i);
			//cout<<y<<"\n";
			int c=0;
			for(int j=1;j<=m+n;j++){
				string z="";
				for(int l=j;l<=m+n;l++){
					z+=y[l];
					if(z<s)c++;
					else break;
					if(c>k)break;
				}
			}
			if(c==k){
				for(int i=1;i<=n+m;i++)cout<<y[i];
				cout<<"\n";
				fd=1;
				return;
			}
		}
		return;
	}
	x[id-1]='0';
	dfs(id+1,m);
	x[id-1]='1';
	dfs(id+1,m);
}
void solve(){
	for(int i=0;i+n<=15;i++){
		x="";
		for(int j=0;j<15;j++)x+='0';
		dfs(1,i);
		if(fd)break;
	}
	if(!fd)cout<<"Impossible\n";
}
void out(int xx){
	if(xx==0)return;
	out(f2[xx]);
	for(int i=0;i<f[xx]-f[f2[xx]]-1;i++)cout<<"0";
	if(xx<k)cout<<"1";
}
void solve2(){
	memset(f,0x3f,sizeof f);
	f[0]=0;
	for(int i=1;i<=k;i++){
		int w; 
		if(i<n)w=(i+1)*i/2;
		else w=(i-n+2+i)*(n-1)/2;
		if(w>k)break;
		for(int j=w;j<=k;j++){
			if(i<n&&j==k)continue;
			if(f[j-w]+i+1<f[j])f[j]=f[j-w]+i+1,f2[j]=j-w;
		}
	}
	if(f[k]<=k*2)out(k),cout<<"\n";
	else cout<<"Impossible\n";
}
void solve3(){
	for(int i=1;;i++){
		int sum=i*(i+1)/2;
		if(sum<=k)continue;
		for(int j=0;j<=i;j++){
			for(int z=0;z<=i;z++){
				if(z+j+n>i)break;
				int x=(z+1+z+j+1)*(j+1)/2;
				if(sum-x==k){
					for(int l=0;l<k-z-j-n;l++)cout<<"0";
					for(int l=0;l<n+j;l++)cout<<"1";
					for(int l=0;l<z;l++)cout<<"0";
				}
			}
		}
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(NULL);cin.tie(NULL);cout.tie(NULL);
	cin>>C>>T;
	while(T--){
		fd=0;
		cin>>n>>k>>s;
		if(C>=1&&C<=3){
			solve();
			continue;
		}
		if(C>=4&&C<=6){
			solve2();
			continue;
		}
		if(C>=7&&C<=9){
			solve3();
			continue;
		}
	}
	return 0;
}
