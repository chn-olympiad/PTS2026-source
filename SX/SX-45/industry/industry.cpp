#include<bits/stdc++.h>
using namespace std;
int n,m,ans,v[1005][1005],f[1005][1005],p[1005][1005],fa[1005],f1,f2,x1,x2,s,t,os,oy,r,c,g,top,u[10005],vv[10005],ss[10005],sss[10005],xx;
struct node{
	int id,c;
}su[10005];
bool cmp(node a,node b){
	return a.c>b.c;
}
void d(int o){
	for(int j=1;j<=n;j++){
		if((f[o][j]==1||f[j][o]==1)&&v[o][j]==0&&v[j][o]==0){
			fa[j]=o;
			v[j][o]=v[o][j]=1;
			d(j);
		}
	}
}
void dd(int o){
	for(int j=1;j<=n;j++){
		if(fa[j]==o){
			dd(j);
			su[o].c+=su[j].c;
		}
	}
}
int main(){
	freopen("r","industry.in",stdin);
	freopen("w","industry.out",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<=n-1;i++){
		cin>>u[i]>>vv[i];
		f[u[i]][vv[i]]=f[vv[i]][u[i]]=1;
	}
	int x1=u[1],x2=vv[1];
	for(int i=1;i<=n-1;i++){
		if(u[i]!=x1&&vv[i]!=x1) f1=1;
		if(u[i]!=x2&&vv[i]!=x2) f2=1;
	}
	if(f1==0) xx=x1;
	else if(f2==0) xx=x2;
	if(f1==1&&f2==1&&n<100000){
		for(int i=1;i<=n;i++){
  			for(int j=1;j<=n;j++){
				su[j].c=1;
				su[j].id=j;
			}
			memset(fa,0,sizeof(fa));
			memset(v,0,sizeof(v));
			memset(ss,0,sizeof(ss));
			memset(sss,0,sizeof(sss));
			top=0,g=0;
			d(i);
			dd(i);
			sort(su+1,su+1+n,cmp);
			for(int j=1;j<=n;j++){
				top++;
				ss[top]=su[j].c;
				if(ss[top]==ss[top-1]){
					sss[top+g]=1;
					g++;
				}
			}
			for(int k=1;k<=n;k++){
				if(sss[k]==1){
					p[i][su[k].id]=k-1;
				}
				else p[i][su[k].id]=k;
			}
		}
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		ans=0;
		cin>>s>>t>>os>>oy>>r;
		if(os==0&&oy==0){
			if(p[s][t]<=r) ans++;
		}
		if(f1==0||f2==0){
			if(os==0&&oy==0){
				if(r>=3) ans=1;
			}
			if(os==0&&oy==1&&xx!=s&&xx!=t){
				if(r>=3) ans=3;
				if(r==2) ans=2;
				if(r==1) ans=1;
			}
			if(os==1&&oy==0&&xx!=s&&xx!=t){
				if(r>=3) ans=3;
				if(r==2) ans=2;
				if(r==1) ans=1;
			}
			if(os==1&&oy==1&&xx!=s&&xx!=t){
				if(r>=3) ans=9;
				if(r==2) ans=7;
				if(r==1) ans=3;
			}
			if(os==1&&oy==1&&(xx==s||xx==t)){
				if(r>=3) ans=4;
				if(r==2) ans=4;
				if(r==1) ans=2;
			}
			if(os==1&&oy==0&&xx==s){
				if(r>=3) ans=2;
				if(r==2) ans=2;
				if(r==1) ans=1;
			}
			if(os==1&&oy==0&&xx==t){
				if(r>=3) ans=2;
				if(r==2) ans=2;
				if(r==1) ans=1;
			}
		}
		cout<<ans<<endl;
	}
	return 0;
}
