#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,t,n,m,a[255],b[255],c[255],s[255],f[255][255][2];
struct nd{int x,y,z;}g[255][255][2];
void print(int x,int y,int op){
	while(x+y>1){
		int p=g[x][y][op].x,q=g[x][y][op].y,o=g[x][y][op].z;
		if(p==x-2)cout<<2<<" ";else cout<<1<<" ";x=p,y=q,op=o;
	}
}
signed main(){
	freopen("night2.in","r",stdin);freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>C>>t,f[0][1][0]=f[1][0][1]=1;
	for(int s=2;s<=250;s++)for(int i=0;i<=s;i++)for(int k:{0,1}){
		int j=s-i;
		if(i>1&&f[i-2][j+1][k])g[i][j][k]={i-2,j+1,k},f[i][j][k]=1;
		if(j>1&&f[i+1][j-2][k])g[i][j][k]={i+1,j-2,k},f[i][j][k]=1;
	}
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i],s[i]=s[i-1]^a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(C<=2){
			int ff=0;
			for(int i=0;i<(1<<n-m);i++){
				int l=n+1,r=2*n;
				for(int j=l;j<=r;j++)c[j]=a[j-l+1];
				for(int k=0;k<n-m;k++){
					if(i>>k&1)c[++r]=c[l]^c[l+1],l+=2;
					else c[--l]=c[r]^c[r-1],r-=2;
				}
				int flag=1;for(int j=l;j<=r;j++)flag&=c[j]==b[j-l+1];
				if(flag){
					ff=1;cout<<"Yes\n";
					for(int k=0;k<n-m;k++)cout<<2-(i>>k&1)<<" ";cout<<"\n";break;
				}
			}
			if(!ff)cout<<"No\n";continue;
		}
		if(C==3){
			int s=0;for(int i=1;i<=n;i++)s^=a[i];
			if(s==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<1<<" ";cout<<"\n";
			}
			else cout<<"No\n";continue;
		}
		int s1=0,s2=0;
		for(int i=1;i<=n;i++)s1^=a[i];for(int i=1;i<=m;i++)s2^=b[i];
		if(s1!=s2){cout<<"No\n";continue;}
		int flag=0;
		for(int i=1;i<=n;i++)for(int j=i;j<=n;j++){
			if(flag)break;
			if((s[j]^s[i-1])==b[1]){
				if(f[n-j][i-1][0]&&f[0][j-i+1][1]){
					cout<<"Yes\n",flag=1;
					print(n-j,i-1,0),print(0,j-i+1,1);
					break;
				}
				if(f[n-j][i-1][1]&&f[0][j-i+1][0]){
					cout<<"Yes\n",flag=1;
					print(n-j,i-1,1),print(0,j-i+1,0);
					break;
				}
			}
			if((s[j]^s[i-1])==b[2]){
				if(f[n-j][i-1][0]&&f[0][j-i+1][0]){
					cout<<"Yes\n",flag=1;
					print(n-j,i-1,0),print(0,j-i+1,0);
					break;
				}
				if(f[n-j][i-1][1]&&f[0][j-i+1][1]){
					cout<<"Yes\n",flag=1;
					print(n-j,i-1,1),print(0,j-i+1,1);
					break;
				}
			}
		}
		if(!flag)cout<<"No\n";else cout<<"\n";
	}
} 
