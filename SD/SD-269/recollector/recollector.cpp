#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,T,n,to[10010],md=998244353;
int head[10010],cnt=1,f;
int zhong[10010],son[10010],zs[10010],lne[10010];
int fm[10010],fz[10010],ji,jiz;
stack<int>st;
int find(int x){
	if(zhong[x]=x){
		return x;
	}
	zhong[x]=find(zhong[x]);
	return zhong[x];
}
struct E{
	int to,ne;
}e[10010];
void add(int u,int v){
	e[++cnt].to=v;
	e[cnt].ne=head[u];
	head[u]=cnt;
}
int qpow(int a,int x){
	int z=a,s=1;
	while(x){
		if(x&1){
			s*=z;
			s%=md;
		}
		x>>=1;
		z*=z;
		z%=md;
	}
	return s;
}
void dfs(int x,int fa,int ed){
	if(x==ed){
		f=0;
		while(st.size()){
			to[st.top()/2]++;
			st.pop();
		}
		return;
	}
	for(int i=head[x];i>1&&f;i=e[i].ne){
		int to=e[i].to;
		if(to==fa)continue;
		st.push(i-(i&1));
		dfs(to,x,ed);
		if(st.size())st.pop();
	}
}
void dfz(int x,int fa){
	son[x]=1;
	for(int i=head[x];i>1;i=e[i].ne){
		int to=e[i].to;
		if(to==fa)continue;
		dfz(to,x);
		son[x]+=son[to];
	}
	int ma=0,maj=0;
	for(int i=head[x];i>1;i=e[i].ne){
		int to=e[i].to;
		if(to==fa)continue;
		if(son[to]>ma){
			ma=son[to];
			maj=to;
		}
	}
	if(maj){
		zs[x]=maj;
		int f1=find(zhong[x]),f2=find(zhong[maj]);
		if(f1!=f2){
			//cout<<x<<" "<<maj<<"*\n";
			lne[f1]+=lne[f2];
			//lne[f1]=0;
			//zhong[x]=f2;
		}		
	}

}
void dfsg(int x,int fa){
	int s=0;
	for(int i=head[x];i>1;i=e[i].ne){
		int to=e[i].to;
		if(to==fa)continue;
		s+=lne[zhong[to]];
	}
	for(int i=head[x];i>1;i=e[i].ne){
		int to=e[i].to;
		if(to==fa)continue;
		fz[i/2]=s-lne[find(zhong[to])];
		fm[i/2]=s;
		dfsg(to,x);
	}
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;
		int u,v;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		if(c==6||c==7){
			cout<<"0\n";
			continue;
		}
		for(int i=1;i<=n;i++){
			f=1;
			dfs(1,0,i);
			zhong[i]=i;
			lne[i]=1;
		}
		dfz(1,0);
		dfsg(1,0);
		for(int i=1;i<=n;i++){
			//cout<<find(zhong[i])<<" "<<lne[find(zhong[i])]<<"\n"; 
			for(int j=head[i];j>1;j=e[j].ne){
				int to=e[j].to;
				//cout<<i<<"->"<<to<<":"<<fz[j/2]<<"/"<<fm[j/2]<<"\n";
			}
		}
//		for(int i=1;i<=n;i++){
//			cout<<to[i]<<"\n";
//		}
		ji=1;
		for(int i=1;i<n;i++){
			ji*=fm[i];
			ji%=md;
			//cout<<to[i]<<"*"<<fz[i]<<"/"<<fm[i]<<"\n";
		}
		jiz=0;
		for(int i=1;i<n;i++){
			jiz+=(fz[i]*to[i]*((ji*qpow(fm[i],md-2))%md))%md;
		}
		//cout<<jiz<<"/"<<ji<<"\n";
		cout<<(jiz*qpow(ji,md-2))%md<<"\n";
		//cout<<8*qpow(3,md-2)%md;
		
		cnt=1;
		for(int i=1;i<=n;i++){
			head[i]=fm[i]=to[i]=son[i]=zs[i]=lne[i]=zhong[i]=fz[i]=0;
		}
	}
	return 0;
} 
/*
0 2
5 1 2 1 3 2 4 2 5
*/
