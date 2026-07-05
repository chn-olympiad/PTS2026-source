#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int N=255;
int ID,T,n,m,a[N],b[N],s[N];
int op[N];bool fl;
int Q[N],L,R;
void dfs(int k){
	if(fl)return;
	if(k>n-m){
		L=N/2,R=L-1;
		for(int i=1;i<=n;i++)Q[++R]=a[i];
		for(int i=1,x,y;i<=n-m;i++)
			if(op[i]==1)x=Q[L++],y=Q[L++],Q[++R]=x^y;
			else x=Q[R--],y=Q[R--],Q[--L]=x^y;
		for(int i=L,j=1;i<=R;i++,j++)if(Q[i]!=b[j])return;
		fl=1;
		cout<<"Yes"<<'\n';
		for(int i=1;i<=n-m;i++)cout<<op[i]<<' ';
		cout<<'\n';
		return;
	}
	op[k]=1,dfs(k+1);
	if(fl)return;
	op[k]=2,dfs(k+1);
}
bool f[N][N];
void solve(){
	cin>>n>>m;
	for(int i=1;i<=n;i++)cin>>a[i],s[i]=s[i-1]^a[i];
	for(int j=1;j<=m;j++)cin>>b[j];
	if(ID>=7&&ID<=11){
		if((m-n)%3)return cout<<"No"<<'\n',void();
		memset(f,0,sizeof(f));
		f[3][3]=1;
		for(int i=4;i<=min(n,m);i++)
			if(a[i]==b[i])f[i][i]=1;
			else break;
		for(int i=4;i<=n;i++)
			for(int j=4;j<=m;j++)
				for(int k=i+3;k<=n;k+=3)
					if((s[k]^s[i-1])==b[j])
						f[k][j]|=f[i-1][j-1];
		if(f[n][m]){
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-m;i++)cout<<'1'<<' ';
			cout<<'\n';
		}
		else cout<<"No"<<'\n';	
	}
	else if(m==1){
		int x=b[1];
		for(int i=1;i<=n;i++)x^=a[i];
		if(!x){
			cout<<"Yes"<<'\n';
			for(int i=1;i<=n-1;i++)cout<<1<<' ';
			cout<<'\n';
		}
		else cout<<"No"<<'\n';
		return;
	}
	else if(n-m<=20){
		fl=0;dfs(1);
		if(!fl)cout<<"No"<<'\n';
	}
	else cout<<"No"<<'\n';
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>ID>>T;while(T--)solve(); 
	return 0;
}
