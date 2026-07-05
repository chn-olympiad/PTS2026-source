#include<iostream>
#include<deque>
using namespace std;
int tc,t,n,m,a[260],b[260],pd;
deque<int> t1f;
void qj(int k,int z){
	if(k==n-m){
		for(int i=1;i<=m;i++)
			if(t1f[i-1]!=b[i])
				return;
		pd=1;
		cout<<"Yes\n";
		for(int i=0;i<k;i++){
			if(z>>i&1)
				cout<<2<<' ';
			else
				cout<<1<<' ';
		}
		cout<<'\n';
		return;
	}
	int kx,ky;
	kx=t1f.front();
	t1f.pop_front();
	ky=t1f.front();
	t1f.pop_front();
	t1f.push_back(kx^ky);
	qj(k+1,z);
	t1f.pop_back();
	t1f.push_front(ky);
	t1f.push_front(kx);
	if(pd)
		return;
	kx=t1f.back();
	t1f.pop_back();
	ky=t1f.back();
	t1f.pop_back();
	t1f.push_front(kx^ky);
	qj(k+1,z^1<<k);
	t1f.pop_front();
	t1f.push_back(ky);
	t1f.push_back(kx);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>tc>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		if(tc==1 || tc==2){
			t1f.clear();
			for(int i=1;i<=n;i++)
				t1f.push_back(a[i]);
			pd=0;
			qj(0,0);
			if(!pd)
				cout<<"No\n";
		}
		else if(m==1){
			for(int i=1;i<=n;i++)
				b[1]^=a[i];
			if(!b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-1;i++)
					cout<<1<<' ';
				cout<<'\n';
			}
			else
				cout<<"No\n";
		}
		else
			cout<<"No\n";
	}
	return 0;
}
