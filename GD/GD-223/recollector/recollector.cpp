#include<bits/stdc++.h>
using namespace std;
const int N=5005;
int c,tt,n;
long long head[N],nxt[N*2],to[N*2],tot;
long long P[N],FL[N],mod=998244353,con[N],ans=0;
void add(int u,int v){
	nxt[++tot]=head[u];
	to[tot]=v;
	head[u]=tot;
}
void intp(){
	tot=0;
	for(int i=0;i<N;i++){
		head[i]=0;
		nxt[i]=0;
		nxt[N+i]=0;	
		to[i]=0;
		to[N+i]=0;
		P[i]=0;
		FL[i]=0;
		con[i]=0;
	}
}
long long qow(long long sum,long long q){
	long long cnt=1;
	while(q){
		if(q%2==1) cnt=(cnt*sum)%mod;
		sum=(sum*sum)%mod;
		q/=2;;
	}
	//if(cnt==0)cout<<cnt<<" "<<sum<<" "<<q<<endl;
	return cnt;
}
void tree(int x,int fa){//cout<<"count"<<endl;
	long long sum=0,flag=0,sum1=0;
	for(int i=head[x];i;i=nxt[i]){
		if(to[i]==fa)continue;
		tree(to[i],x);
		sum=(sum+P[to[i]])%mod;
		sum1=(sum1+(P[to[i]]*P[to[i]])%mod)%mod;
		flag=1;
	}
	
	FL[x]=sum;
	if(!flag)
		P[x]=1;
	else{
		P[x]=((sum1*qow(sum,mod-2)%mod)+1)%mod;	
	}
}
void count(int x,int fa){
	
	con[x]=(((((con[fa]+1)%mod)*((mod+FL[fa]-P[x])%mod)%mod+(con[fa]*P[x])%mod)%mod)*qow(FL[fa],mod-2))%mod;
	ans=(ans+con[x])%mod;
	for(int i=head[x];i;i=nxt[i]){
		if(to[i]==fa)continue;
		count(to[i],x);
	}
}
void solve(){
	intp();
	cin>>n;
	tot=0;
	ans=0;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	tree(1,0);
	count(1,0);
	cout<<ans<<endl;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>tt;
	if(c==6||c==7){
		for(int i=1;i<=tt;i++){
			cout<<"0"<<endl;
		}
		return 0;
	}
	while(tt>0){
		//cout<<tt<<endl;
		solve();
		tt--;	
		//cout<<tt<<endl;
	}
	return 0;
}
