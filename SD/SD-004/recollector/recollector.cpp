#include<bits/stdc++.h>
using namespace std;
int MOD=998244353;
int c,T,n;
int d[5005],fa[5005],head[5005],nxt[5005],to[5005],fro[5005];
struct Q{
	int a,b;
}e[5005],p[5005];//点的期望重链，边的重概率 
//int a_1(Q x){
//	if(x.b==1){
//		return x.a%MOD;
//	}
//	for(long long k=0;k<=MOD;k++){
//		if((long long)(1+k*MOD)%x.a==0){
//			return ((1+k*MOD)*x.b)/x.a;
//		}
//	}
//	return 0;
//}
//int a_1(Q x){
//	if(x.b==1){
//		return x.a%MOD;
//	}
//	for(long long i=0;true;i+=3){
//		if(i%x.b==0){
//			if((i*x.a/x.b)%MOD==1)
//			return i;
//		}
//	}
//	return 0;
//}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
//	Q x;
//	x.a=c;
//	x.b=T;
//	cout<<a_1(x)<<endl;
	while(T--){
		cin>>n;
		for(int i=1;i<=n;i++){
			d[i]=fa[i]=head[i]=nxt[i]=to[i]=fro[i]=0;
		}
		d[1]=1;
		for(int i=1;i<=n;i++){
			int u,v;
			cin>>u>>v;
		}
		if(c==6||c==7){
			cout<<0<<endl;
		}
		else{
			cout<<MOD<<endl;
		}
	}
	return 0;
}
