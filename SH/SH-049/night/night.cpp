#include<bits/stdc++.h>
int C,T;
int a[300],b[300],n,m;
int q[903],head,tail;
int stk[303],tp;
bool flag=0;
void solve_easy(int len){
	if(flag) return;
	if(len==m){
		bool f=1;
		for(int i=head,j=1;i<=tail;i++,j++){
			if(q[i]!=b[j]) {
				f=0; break;
			}
		}
		if(f) {
			std::cout<<"Yes\n";
			for(int i=1;i<=tp;i++){
				std::cout<<stk[i]<<" ";
			}
			std::cout<<"\n";
			flag=1; 
		}
		return;
	}
	stk[++tp]=1;
	int u=q[head],v=q[head+1];
	q[++tail]=q[head]^q[head+1];
	head+=2;
	solve_easy(len-1);
	tail--;
	q[--head]=v; q[--head]=u;
	stk[tp]=2;
	u=q[tail],v=q[tail-1];
	q[--head]=q[tail]^q[tail-1];
	tail-=2;
	solve_easy(len-1);
	head++;
	q[++tail]=v; q[++tail]=u;
}
void solve(){
	flag=0;
	std::cin>>n>>m;
	for(int i=1;i<=n;i++){
		std::cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		std::cin>>b[i];
	}
	if(n<=16){
		head=n+1;tail=2*n;
		for(int i=1;i<=n;i++) q[i+n]=a[i];
		tp=0;
		solve_easy(n);
		if(!flag){
			std::cout<<"No\n";
		}
	}
	else if(m==1){
		int tot=0;
		for(int i=1;i<=n;i++)tot^=a[i];
		if(tot==b[1]){
			std::cout<<"Yes\n";
			for(int i=1;i<=n-m;i++){
				std::cout<<1<<" ";
			}
			std::cout<<"\n";
		}else{
			std::cout<<"No\n";
		}
	}
	else{
		std::cout<<"No\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	std::cin>>C>>T;
	while(T--) solve();
}
