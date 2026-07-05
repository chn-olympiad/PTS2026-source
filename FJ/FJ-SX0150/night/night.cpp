#include<bits/stdc++.h>

using namespace std;

int c,T,n,m,A[255],B[255],sum,Sum,C[255];
deque<int>q;
bool check() {
	for(int i=1;i<=m;i++) {
		if(q.front()!=B[i]) return 0;
		q.pop_front();
	}
	return 1;
}
int main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--) {
		cin>>n>>m,sum=Sum=0;
		for(int i=1;i<=n;i++) cin>>A[i],sum^=A[i],C[i]=(C[i-1]^A[i]);
		for(int i=1;i<=m;i++) cin>>B[i],Sum^=B[i];
		if(sum!=Sum) {
			cout<<"No\n";
			continue;
		}
		if(c==1||c==2) {
			int flag=0;
			for(int i=0;i<(1<<(n-m));i++) {
				while(!q.empty()) q.pop_front();
				for(int j=1;j<=n;j++) q.push_back(A[j]);
				for(int j=1;j<=n-m;j++) {
					if((i&(1<<(j-1)))==0) {
						int x,y;
						x=q.front(),q.pop_front(),y=q.front(),q.pop_front(),q.push_back(x^y);
					}
					else {
						int x,y;
						x=q.back(),q.pop_back(),y=q.back(),q.pop_back(),q.push_front(x^y);
					}
				}
				if(check()) {
					flag=1;
					cout<<"Yes\n";
					for(int j=1;j<=n-m;j++) if(i&(1<<(j-1))) cout<<"2 ";
					else cout<<"1 ";
					cout<<"\n";
					break;
				}
			}
			if(!flag) cout<<"No\n";
			continue;
		}
		if(m==1) {
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<"1 ";
			cout<<"\n";
			continue;
		}
		if(m==2) {
			int flag=0;
			for(int i=1;i<=n;i++) for(int j=i;j<=n;j++) if((i+n)%3!=1&&(j+n)%3==0&&B[1]==(C[j]^C[i-1])) flag=1;
			reverse(A+1,A+n+1),swap(B[1],B[2]);
			for(int i=1;i<=n;i++) C[i]=(C[i-1]^A[i]);
			for(int i=1;i<=n;i++) for(int j=i;j<=n;j++) if((i+n)%3!=1&&(j+n)%3==0&&B[1]==(C[j]^C[i-1])) flag=1;
			reverse(A+1,A+n+1),swap(B[1],B[2]);
			if(flag) {
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++) cout<<"1 ";
				cout<<"\n";
			}
			else cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++) cout<<"1 ";
		cout<<"\n";
	}
	return 0;
}