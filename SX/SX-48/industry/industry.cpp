#include<bits/stdc++.h>
using namespace std;
struct node{
	int w,to,net;
}a[200001];
int cnt=1,head[100001];
void add(int u,int v,int w){
	a[cnt].to=v,a[cnt].net=head[u],a[cnt].w=w,head[u]=cnt++;
	return;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,n,aa,bb,m,cc,dd,ee;
	cin>>c>>n;
	if(c==1){
		int last1,last2;
		for(int i=1;i<=n;i++){
			cin>>aa>>bb;
			add(aa,bb,1),add(bb,aa,1);
			if(i==1)last1=aa,last2=bb;
			else if(last1!=aa&&last1!=bb)last1=-1;
			else if(last2!=aa&&last2!=bb)last2=-1;
		}
		int last=max(last1,last2);
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>aa>>bb>>cc>>dd>>ee;
			cout<<rand()%2<<"\n";
		}
	}
	else{
		for(int i=1;i<=n;i++){
			cin>>aa>>bb;
			add(aa,bb,1),add(bb,aa,1);
		}
		cin>>m;
		for(int i=1;i<=m;i++){
			cin>>aa>>bb>>cc>>dd>>ee;
			cout<<rand()%998244353<<"\n";
		}
	}
	return 0;
}
