#include<bits/stdc++.h>
using namespace std;
long long n,m,cc,t,a[10500],b[10050],opt[10050],flag;
struct fym{
	long long front,next,zhi;
}c[10050];
void solve1(){
	long long ans1=0;
	for(int i=1;i<=n;i++) ans1=ans1^a[i];
	if(ans1==b[1]){
		cout<<"Yes"<<endl;
		for(int i=1;i<=n-m;i++){
			cout<<1; if(i!=n-m) cout<<" ";
		}
		cout<<endl;
	}
	else cout<<"No"<<endl;
}
void dfs(int cen){
	if(cen==n-m+1){
		 int head=1; int tail=n; c[0].next=1; 
		 for(int i=1;i<=n;i++) c[i].front=i-1,c[i].next=i+1;
		 for(int i=1;i<=n;i++) c[i].zhi=a[i];
		 for(int i=1;i<=n-m;i++){
			 if(opt[i]==1){
				 c[c[c[head].next].next].front=c[head].front;
				 c[c[head].front].next=c[c[head].next].next;
				 int head1=c[c[head].next].next;
				 long long kkk=c[head].zhi^c[c[head].next].zhi;
				 c[head].zhi=kkk; c[head].next=c[tail].next;
				 c[c[tail].next].front=head;
				 c[head].front=tail; c[tail].next=head; 
				 tail=head; head=head1;
			}
			if(opt[i]==2){
				c[c[c[tail].front].front].next=c[tail].next; 
				c[c[tail].next].front=c[c[tail].front].front;
				int tail1=c[c[tail].front].front;
				long long kkk=(c[tail].zhi^c[c[tail].front].zhi);
				 c[tail].zhi=kkk; c[tail].front=c[head].front;
				 c[c[head].front].next=tail;
				 c[tail].next=head; c[head].front=tail;
				 head=tail; tail=tail1;
			}
		}
		int u=0; 
		for(int i=1;i<=m;i++){
			if(c[c[u].next].zhi!=b[i]) return;
			u=c[u].next;
		}
		flag=1; cout<<"Yes"<<endl; 
		for(int i=1;i<=n-m;i++){
			cout<<opt[i]; if(i!=n-m) cout<<" ";
		}
		cout<<endl;
		return ;
	}
	opt[cen]=1; dfs(cen+1); if(flag) return;
	opt[cen]=2; dfs(cen+1); if(flag) return;
}
void solve2(){
	flag=0; dfs(1);
	if(!flag) cout<<"No"<<endl;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cc>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(m==1) solve1();
		else solve2();
	}
	return 0;
}
