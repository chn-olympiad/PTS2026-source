#include <bits/stdc++.h>
using namespace std;
int c,t;
int n,m;
const int N=255;
int a[N],b[N];
inline int read(){
	int k=0,k2=1;
	char c=getchar();
	while(c<'0'||c>'9'){ if(c=='-') k2=-1;c=getchar(); }
	while(c>='0'&&c<='9') k=k*10+c-'0',c=getchar();
	return k*k2;
}
void solve(){
	n=read(),m=read();
	for(int i=1;i<=n;i++) a[i]=read();
	for(int j=1;j<=m;j++) b[j]=read(); 
	if(n==m){
		int o=1;
		for(int i=1;i<=n;i++) if(a[i]!=b[i]){ o=0;break; }
		if(o){
			cout<<"Yes\n";
			cout<<"\n";
		} 
		else cout<<"No\n";
	}
	else if(b[1]==b[2]&&b[2]==b[3]&&b[3]==1){
		int num=0;
		int o=0,k=0;
		int v[N];
		int id=1;
		for(int i=n;i>=4;i--){
			o^=a[i],k++;
			if(o==b[m-id+1]&&k>=4&&(k-4)%3==0){
				v[id++]=k;
				k=0;
				o=0;
			}
		}
		if(o==0&&k==0){
			cout<<"Yes\n";
			for(int i=1;i<id;i++){
				for(int j=1;j<=(v[i]-4)/3;j++) cout<<"2 2 1 ";
				cout<<"2 2 ";
			}
			for(int i=1;i<id;i++) cout<<"1 ";
			cout<<"\n";
		}
		else{
			cout<<"No\n";
		}
	}
	else if(m==1){
		int o=0;
		for(int i=1;i<=n;i++) o^=a[i];
		if(o==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"2 ";
			cout<<"\n";
		}
		else cout<<"No\n";
	}
	else if(m==2){
		int o=0;
		for(int i=1;i<=n;i++) o^=a[i];
		if(o^b[1]==b[2]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"2 ";
			cout<<"\n"; 
		}
		else cout<<"No\n";
	}
	else cout<<"No\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	c=read(),t=read();
	while(t--) solve();
	return 0;
}
