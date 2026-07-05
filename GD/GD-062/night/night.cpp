#include <bits/stdc++.h>
#define maxn 255
using namespace std;
int c,T,n,m,a[maxn],b[maxn],sa[maxn];
void baoli(){
	deque<int>q;
	for(int i=0;i<(1<<n-m);i++){
		for(int j=1;j<=n;j++) q.push_back(a[j]);
		for(int j=0;j<n-m;j++){
			if((i>>j)&1){
				int p1=q.front();
				q.pop_front();
				int p2=q.front();
				q.pop_front();
				q.push_back(p1^p2);
			}
			else{
				int p1=q.back();
				q.pop_back();
				int p2=q.back();
				q.pop_back();
				q.push_front(p1^p2);
			}
		}
		int sum=0;
		for(int j=1;j<=m;j++){
			if(q.front()==b[j]) sum++;
			q.pop_front();
		}
		if(sum==m){
			cout<<"Yes\n";
			for(int j=0;j<n-m;j++){
				if((i>>j)&1) cout<<"1 ";
				else cout<<"2 "; 
			}
			cout<<"\n";
			return;
		}
	}
	cout<<"No\n";
}
void sol1(){
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++) cout<<"1 ";
	cout<<"\n";
}
void sol2(){
	for(int i=1;i<=n;i++) sa[i]=sa[i-1]^a[i];
	for(int l=1;l<=n;l++){
		for(int r=l;r<=n;r++){
			if(sa[r]^sa[l-1]==b[1]){
				
			}
		}
	}
}
void sol3(){
	for(int i=1;i<=m;i++){
		if(a[i]!=b[i]) return cout<<"No\n",void();
	}
	if((n-m)%3!=0) return cout<<"No\n",void();
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++){
		if(i&1) cout<<"2 ";
		else cout<<"1 ";
	}
	cout<<"\n";
}
void sol4(){
	
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--){
		int xx=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i],xx^=a[i];
		for(int i=1;i<=m;i++) cin>>b[i],xx^=b[i];
		if(xx){
			cout<<"No\n";
			continue;
		}
		if(m==1) sol1();
		else baoli();
	} 
	cout.flush();
	fclose(stdin);
	fclose(stdout);
} 
