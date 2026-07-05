#include<bits/stdc++.h>
using namespace std;
const int N=300;
int c,T,n,m,k;
int a[N],b[N],d[N];
bool chk(int *a,int *b,int n){
	for(int i=1;i<=n;i++) if(a[i]!=b[i]) return false;
	return true;
}
void solve1(){
	deque<int> q;
	for(int msk=0;msk<(1<<(k));msk++){
		while(!q.empty()) q.pop_front();
		for(int i=1;i<=n;i++) q.push_back(a[i]);
		for(int i=1;i<=k;i++){
			if((msk>>(i-1))&1){
				int f1=q.front();q.pop_front();int f2=q.front();q.pop_front();
				q.push_back(f1^f2);
			}else{
				int f1=q.back();q.pop_back();int f2=q.back();q.pop_back();
				q.push_front(f1^f2);
			}
		}
		int tp=0;
		while(!q.empty()) d[++tp]=q.front(),q.pop_front();
		if(chk(d,b,m)){
			cout<<"Yes\n";
			for(int i=1;i<=k;i++) cout<<2-((msk>>(i-1))&1)<<' ';
			cout<<'\n';
			return;
		}
	}cout<<"No\n";
}void solve2(){
	int r=0;
	for(int i=1;i<=n;i++) r^=a[i];
	if(b[1]==r){
		cout<<"Yes\n";
		for(int i=1;i<=k;i++) cout<<1<<' ';
		cout<<'\n';
		return;
	}cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;while(T--){
		cin>>n>>m;k=n-m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(n==m){cout<<(chk(a,b,n)?"Yes\n\n":"No\n");continue;}
		if(1<=c&&c<=2){solve1();continue;}
		else if(c==3){solve2();continue;}
		else{
			int s1=0,s2=0;
			for(int i=1;i<=n;i++) s1^=a[i];
			for(int i=1;i<=m;i++) s2^=b[i];
			puts(s1==s2?"Yes":"No");
			if(s1==s2) {
				for(int i=1;i<=n-m;i++) cout<<1<<' ';
				puts("");
			}
		}
	}return 0;
}
/*
1 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/
