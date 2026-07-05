#include<bits/stdc++.h>
#define ll long long
#define N 300
using namespace std;
int n,m,a[N],b[N],p[N],flag=0;
void check(){
	int mn=n-m;
	deque<int> dq;
	for(int i=1;i<=n;i++)
	dq.push_back(a[i]);
	for(int x,y,i=1;i<=mn;i++){
		if(p[i]==1){
			x=dq.front();dq.pop_front();
			y=dq.front();dq.pop_front();
			dq.push_back(x^y);
		}
		if(p[i]==2){
			x=dq.back();dq.pop_back();
			y=dq.back();dq.pop_back();
			dq.push_front(x^y);
		}
	}bool rig=1;
	for(int i=1;i<=m;i++){
		if(b[i]!=dq.front()) rig=0;
		dq.pop_front();
	}
	if(rig){
		flag=1;
		cout<<"Yes"<<endl;
		for(int i=1;i<=mn;i++)
		cout<<p[i]<<" ";
		cout<<endl;
	}
}
void dfs(int node){
	if(node>n-m) {check();return;}
	if(flag==1) return;
	p[node]=1;
	dfs(node);
	if(flag==1) return;
	p[node]=2;
	dfs(node);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		cin>>a[i];
		for(int i=1;i<=m;i++)
		cin>>b[i];
		if(c==1||c==2){
			flag=0;
			dfs(1);
			if(flag==0) cout<<"No"<<endl;
		}
		if(c==3||m==1){
			for(int i=1;i<=n;i++)
			b[1]^=a[i];
			if(b[1]==0){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-1;i++) cout<<1<<" ";
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
		if(m==2){
			int pre[N];pre[0]=0;
			for(int i=1;i<=n;i++)
			pre[i]=pre[i-1]^a[i];
			flag=0;
			for(int x=1;x<=n;x++)
			for(int y=1;y<=n;y++){
				if(flag==1) break;
				int cnt1=pre[y]^pre[x-1],cnt2=pre[n]^cnt1;
				if(((cnt1==b[1]&&cnt2==b[2])||(cnt1==b[2]&&cnt2==b[1]))&&((x-1)*2+n-y)%3!=0&&(y-x+1)%3!=0){
					if(((x-1)*2+n-y)%3==1&&(y-x+1)*2%3==1){
						if(cnt1==b[2]) flag=1;
					}if(((x-1)*2+n-y)%3==1&&(y-x+1)*2%3==2){
						if(cnt1==b[1]) flag=1;
					}if(((x-1)*2+n-y)%3==2&&(y-x+1)*2%3==1){
						if(cnt1==b[1]) flag=1;
					}if(((x-1)*2+n-y)%3==2&&(y-x+1)*2%3==2){
						if(cnt1==b[2]) flag=1;
					}
				}
			}
			if(flag==0) cout<<"No"<<endl;
			if(flag==1) {
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)
				cout<<"1 ";
				cout<<endl;
			}
		}
	}
	return 0;
}
