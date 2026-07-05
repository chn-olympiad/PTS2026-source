#include<bits/stdc++.h>
#include<deque>
using namespace std;
#define ll long long
const int N=2004;
int c,T;
int as[N];
int vs[N];
ll a[N],b[N];
int n,m;
deque<ll> q,q2;
int check(int S){
	for(int i=1;i<=n;i++) vs[i]=2;
	int ct=1;
	while(S){
		if(S&1) vs[ct]=1;
		ct++; S>>=1;
	}
	for(int i=1;i<=n-m;i++){
		if(vs[i]==1){
			ll u=q.front();
			q.pop_front();
			ll uu=q.front();
			q.pop_front();
			q.push_back(u^uu);
		}else{
			ll u=q.back();
			q.pop_back();
			ll uu=q.back();
			q.pop_back();
			q.push_front(u^uu);
		}
	}
	int fll=0;
	for(int i=1;i<=m;i++){
		ll u=q.front();q.pop_front();
		if(u!=b[i]) fll=1;
	}
	if(!fll) {
		printf("Yes\n");
		for(int i=1;i<=n-m;i++){
			printf("%d ",vs[i]);
		}
		printf("\n");
		return 1;
	}
	else return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&m);
		ll yh=0;
		for(int i=1;i<=n;i++){
			scanf("%lld",&a[i]);yh^=a[i];
		}
		for(int i=1;i<=m;i++){
			scanf("%lld",&b[i]);
		}
		if(m==1&&yh!=b[1]){
			printf("No\n");
			continue;
		}else if(m==1&&yh==b[1]){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				printf("1 ");
			}
			printf("\n");
		}else if(m!=1){
			q2.clear();q.clear();
			for(int i=1;i<=n;i++) {
				q2.push_back(a[i]);
			}
			int fl=0;
		//	cout<<"---------"<<endl;
			for(int i=0;i<(1<<(n-m));i++){
				q=q2;
			//	cout<<i<<endl;
				int t=check(i);
			//	cout<<i<<" "<<t<<endl;
				if(t==1) {
					fl=1;
					break;
				}
			}
			if(!fl) printf("No\n");
		}else{
			printf("No\n");	
		}
	}
	return 0;
}

