#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int N=255;
int n,m,a[N],b[N],hd,tl,opt[N];
int val[N],pre[N],suf[N];
bool ans;
void dfs(int u){
	if(u>n-m){
		bool tf=1;
		for(int j=1,i=hd;i&&j<=m;i=suf[i],j++)
			if(val[i]!=b[j]){tf=0;break;}
		if(tf)ans=1;
		return ;
	}
	opt[u]=1;
	int x=hd,y=suf[x],z=suf[y],p=tl;
	int valx=val[x],valy=val[y];
	if(n-u+1==3){
		hd=z;pre[z]=0;tl=x;suf[x]=0;
		val[x]=valx^valy;
		suf[z]=x,pre[x]=z;
		
		dfs(u+1);
		
		hd=x;pre[z]=y;tl=z;suf[x]=y;
		val[x]=valx;
		suf[z]=y,pre[x]=0;
	}
	else {
		hd=z;
		suf[x]=suf[y]=0,pre[y]=pre[z]=0;
		val[y]=valx^valy;pre[y]=p;suf[p]=y;
		tl=y;
		
		dfs(u+1);
		
		hd=x;
		suf[x]=y,suf[y]=z,pre[y]=x,pre[z]=y;
		val[y]=valy;suf[p]=0;
		tl=p;
	}
	if(ans)return ;
	opt[u]=2;
	/*int*/p=tl,z=pre[p],y=pre[z],x=hd;
	int valz=val[z],valp=val[p];
	if(n-u+1==3){
		hd=p;tl=y;val[p]=valz^valp;
		pre[p]=0,suf[y]=0;
		suf[p]=y,pre[y]=p;
		
		dfs(u+1);
		
		hd=y;tl=p;val[p]=valp;
		pre[p]=z,suf[y]=z;
		suf[p]=0,pre[y]=0;
	}
	else {
		tl=y;
		pre[z]=pre[p]=0,suf[y]=suf[z]=0;
		val[z]=valz^valp;pre[x]=z,suf[z]=x;
		hd=z;
		
		dfs(u+1);
		
		tl=p;
		pre[z]=y,pre[p]=z,suf[y]=z,suf[z]=p;
		val[z]=valz;pre[x]=0;
		hd=x;
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int Cn,Tn;cin>>Cn>>Tn;
	while(Tn--){
		cin>>n>>m;int xsum=0;ans=0;
		for(int i=1;i<=n;i++)cin>>a[i],xsum^=a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(m==1){
			if(xsum==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
					cout<<"1 ";
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		if(n==m){
			bool tf=1;
			for(int i=1;i<=n;i++)
				if(a[i]!=b[i]){tf=0;break;}
			if(tf)cout<<"Yes\n\n";
			else cout<<"No\n";
			continue;
		}
		if(Cn<=2){
			for(int i=1;i<=n;i++){
				val[i]=a[i],pre[i]=i-1,
				suf[i]=i+1;
			}suf[n]=0;
			hd=1,tl=n;
			dfs(1);
			if(ans){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)
					cout<<opt[i]<<' ';
				cout<<'\n';
			}
			else cout<<"No\n";
		}
		else cout<<"No\n";
	}
	return 0;
}
