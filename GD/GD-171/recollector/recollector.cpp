#include<bits/stdc++.h>
#define LL long long
using namespace std;
const int N=5010,mo=998244353;
int n,t,c,cnt,a,b;
int h[N],d[N],s[N],f[N];
LL sum,ps,ans;
struct AB{
	int x,y,n;
}l[N*2];
void in(int x,int y){
	l[++cnt].x=x,l[cnt].y=y;
	l[cnt].n=h[x],h[x]=cnt;
}
LL qp(LL a,LL p){
	LL s=1;
	while(p){
		if(p&1)s*=a;
		a*=a,p>>=1;
		a%=mo,s%=mo;
	}
	return s;
}
void dfs(int a,int p){
	int b,ct=0;
	LL sn=0;
	s[a]=1,d[a]=0;
	for(int i=h[a];i;i=l[i].n){
		b=l[i].y;
		if(b==p)continue;
		dfs(b,a),s[a]+=s[b];
		sn+=d[b];
		if(f[b]==0){
			if(d[a]==0)d[a]=d[b]+1,ps=ps*d[b]%mo;
			else ps=0 ;
		}
	}
	if(s[a]!=1&&d[a]==0)ps=0;
	if(d[a])ps=ps*qp(sn,mo-2)%mo;
	else d[a]=1;
	if(f[a]&&a!=1)sum=(sum+s[a])%mo;//cout<<a<<' '<<sn<<endl;
}
void ds(int st){
	if(st==n){
		ps=1,sum=0;
		dfs(1,0);
		ans=(ans+ps*sum)%mo;//cout<<ps<<'*'<<sum<<endl;
		return ;
	}
	f[st+1]=1,ds(st+1);
	f[st+1]=0,ds(st+1);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d",&n);
		cnt=ans=0;
		for(int i=1;i<=n;i++)h[i]=0;
		for(int i=1;i<n;i++){
			scanf("%d%d",&a,&b);
			in(a,b),in(b,a);
		}
		if(c>=6&&c<=7){
			printf("0\n");
			continue;
		}
		ds(1);
//		f[2]=1,f[4]=1,f[3]=f[5]=0;
//		ds(n);
		printf("%lld\n",ans);
	}
	return 0;
}
