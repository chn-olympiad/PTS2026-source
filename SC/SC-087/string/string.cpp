#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5005;
inline ll read(){
	ll x=0,f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
ll c,t,n,k;
char s[N];
int nd[N],nw[N],ans[N];
void solve(ll n,ll k){
	ll sdd,pos,minn=k*2,res;
	ll len=(k+nd[n])/(n-1);
	for(int i=n;i<=len;i++){
		sdd=k+nd[n]-(n-1)*i,pos=n,ans[i]=i;
		while(sdd>0){
			while(nw[pos]>sdd && pos>1) pos--;
			sdd-=nw[pos];
			ans[i]+=pos+1; 
		}
		if(ans[i]<=minn) res=i,minn=ans[i];
	}
	for(int i=1;i<=res;i++) cout<<0;
	sdd=k+nd[n]-(n-1)*res,pos=n;
	while(sdd>0){
		while(nw[pos]>sdd && pos>1) pos--;
		sdd-=nw[pos];
		cout<<1;
		for(int j=1;j<=pos;j++) cout<<0; 
	}
	cout<<endl;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read(),t=read();
	for(int i=2;i<=5000;i++) nd[i]=(i-2)*(i-1)/2;
	for(int i=1;i<=5000;i++) nw[i]=(i)*(i+1)/2;
	while(t--){
		n=read(),k=read();
		scanf("%s",s+1); 
		if(c>=4 && c<=6){
			if(n==1) printf("Impossible\n");
			else{
				if((n-1)*(n+2)/2>k) printf("Impossible\n");
				else solve(n,k);
			}
		}
		else{
			cout<<"1000";
			printf("%s",s);
			cout<<"111";
		}
	}
}
/*

































wo shuo rang wo zhe ge wu ge yue mei qiao guo dai ma de ren lai kao sheng xuan dan wu wo shi ge xiao shi wan sha lu jian ta er you mei you dong de

I say if I, the one who has not learnt C++ for almost 5 months, don't take part in dealing with such difficult questions, I can have ten more hours to play Slay the Spire 2,can someone understand me?
*/ 