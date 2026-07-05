#include<bits/stdc++.h>
using namespace std;
long long f[5005][5005],v[5005][5005],fa[5005],c,t,n,a,b,r[5005],l[5005],ll[5005],s,sum,js[50005],xx,hd[100005],as;
double gl1[5005],gl2[5005],gc[100005],qw[5005],ans;
struct node{
	long long nt,to;
}ed[1000005];
void nn(long long aa,long long bb){
	xx++;
	ed[xx].nt=hd[aa];
	ed[xx].to=bb;
	hd[aa]=xx;
}
void dd(int u){
	for(int h=1;h<=n;h++){
		if((f[u][h]==1||f[h][u]==1)&&v[u][h]==0&&v[h][u]==0){
			fa[h]=u;
  		    nn(u,h);
			v[h][u]=v[u][h]=1;
			dd(h);
		}
	}
}
void df(int x){
	if(s==0) l[x]=1;
	s++;
	if(x==1) return;
	l[fa[x]]=l[x]+1;
	df(fa[x]);
}
void q(int x){
	for(int h=1;h<=n;h++){
		if(fa[h]==fa[x]){
			sum+=ll[h];
		}
	}
	gl1[x]=1-ll[x]*1.0/sum;
	gl2[x]=ll[x]*1.0/sum;
}
void qq(int x,int ff){
	for(int e=hd[x];e;e=ed[e].nt){
		int o=ed[e].to;
		if(ff==1){
			gc[o]=gl1[o]*gc[x];
			js[o]=js[x]+1;
 		}
		else{
			gc[o]=gl2[o]*gc[x];
			js[o]=js[x];
		}
		qw[o]+=js[o]*gc[o];
		qq(o,1);
		qq(o,2);
	}
}
int main(){
	freopen("r","recollector.in",stdin);
	freopen("w","recollector.out",stdout);
	cin>>c>>t;
	for(int i=1;i<=t;i++){
		cin>>n;
		xx=0;
		memset(f,0,sizeof(f));
		memset(v,0,sizeof(v));
		memset(r,0,sizeof(r));
		memset(l,0,sizeof(l));
		memset(ll,0,sizeof(ll));
		memset(qw,0,sizeof(qw));
		memset(hd,0,sizeof(hd));
		memset(ed,0,sizeof(ed));
		memset(js,0,sizeof(js));
		memset(gc,0,sizeof(gc));
		memset(qw,0,sizeof(qw));
		memset(gl1,0,sizeof(gl1));
		memset(gl2,0,sizeof(gl2));
		memset(l,0,sizeof(l));
		memset(ll,0,sizeof(ll));
		memset(fa,0,sizeof(fa));
		for(int j=1;j<=n-1;j++){
			cin>>a>>b;
			f[a][b]=1;
		}
		dd(1);
		for(int h=1;h<=n;h++){
			if(r[h]==0) df(h);
			s=0;
			for(int k=2;k<=n;k++){
				if(l[k]>0) l[k]=l[1]-1;
				ll[k]=max(ll[k],l[k]);
			}
			memset(l,0,sizeof(l));
		}
		for(int h=2;h<=n;h++){
			q(h);
			sum=0;
		}
		gc[1]=1;
		qq(1,1);
		memset(js,0,sizeof(js));
		memset(gc,0,sizeof(gc));
		gc[1]=1;
		qq(1,2);
		for(int h=2;h<=n;h++){
			ans=(ans+qw[h]);
		}
		as=ans*1000000000;
		cout<<as%998244353<<endl;
	}
	return 0;
}


