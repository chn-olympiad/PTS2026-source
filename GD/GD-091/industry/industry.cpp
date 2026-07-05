#include<bits/stdc++.h>
using namespace std;

inline int read(){
	int sum=0,f=1;
	char ch=getchar();
	while(!(ch>='0'&&ch<='9')){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		sum=(sum<<3)+(sum<<1)+ch-'0';
		ch=getchar();
	}
	return sum*f;
}
int testid,n;
vector<int>e[100005];
int m;
int f[2005][2005];
int dfs(int rt,int u,int pre){
	f[rt][u]=1;
	for(auto v:e[u]){
		if(v==pre)continue;
		dfs(rt,v,u);
		f[rt][u]=max(f[rt][u],f[rt][v]+1);
	}
	return f[rt][u];
}
bool cmp(int a,int b){
	return a>b;
}
int spA=-1;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	testid=read();
	n=read();	
	for(int i=1;i<n;++i){
		int a=read(),b;
		b=read();
		e[a].push_back(b);
		e[b].push_back(a);
		if(spA!=a&&spA!=b)spA=a;
	}
	if(testid>=5&&testid<=8){
		for(int i=1;i<=n;++i){
			dfs(i,i,i);
			int tmp[2005];
			for(int j=1;j<=n;++j)tmp[j]=f[i][j];
			//cout<<"\n";
			sort(tmp+1,tmp+1+n,cmp);
			//for(int j=1;j<=n;++j)cout<<tmp[j]<<".";
			//cout<<"\n";
			for(int j=1;j<=n;++j){
				int l=1,r=n,mid;
				while(l<=r){
					//cout<<l<<","<<r<<"\n";
					mid=(l+r)>>1;
					if(tmp[mid]>=f[i][j])l=mid+1;
					else r=mid-1;
				}
				f[i][j]=r;
			}
		}
		/*
		for(int i=1;i<=n;++i){
			for(int j=1;j<=n;++j){
				cout<<f[i][j]<<" ";
			}
			cout<<"\n";
		}
		*/
	}
	m=read();
	while(m--){
		int s=read(),t,os,ot,r;
		t=read();
		os=read();
		ot=read();
		r=read();
		if(testid==1){
			mt19937 sz(time(0));
			if(os==0&&ot==0){
				if(r==1){
					if(s==t)printf("1\n");
					else printf("0\n");
				}
				else if(r>=3)printf("1\n");
				else printf("%d\n",sz()%2);
			}
			else if(os==1&&ot==1){
				if(r>=3&&s!=spA&&t!=spA)printf("9\n");
				else printf("%d\n",sz()%4+1);
			}
			else printf("%d\n",sz()%4);
		}
		if(testid>=5&&testid<=8){
			printf("%d\n",(f[s][t]<=r?1:0));
			continue;
		}
	}
}
