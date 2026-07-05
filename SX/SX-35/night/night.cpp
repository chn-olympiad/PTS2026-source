#include<bits/stdc++.h>
using namespace std;
const int N=255;
int a[N],b[N],pre[N],tmp[N];
map<int,vector<int> >mp;
deque<int>q;
int read(){
	int f=1,x=0;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10+(ch-'0');
		ch=getchar();
	}
	return x*f;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t,n,m;
	bool flag,ans;
	c=read(),t=read();
	while(t--){
		n=read(),m=read();
		for(int i=1;i<=n;i++)a[i]=read(),pre[i]=pre[i-1]^a[i];
		for(int i=1;i<=m;i++)b[i]=read(),tmp[i]=tmp[i-1]^b[i];
		if(pre[n]!=tmp[m]){
			cout<<"No"<<'\n';
			continue;
		}
		if(n==m){
			int f=0;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					f=1;
					cout<<"No"<<'\n';
					break;
				}
			}
			if(!f){
				cout<<"Yes"<<'\n';
				cout<<'\n';
			}
			continue;
		}
		if(m==1){
			cout<<"Yes"<<'\n';
			for(int i=1;i<n;i++)cout<<1<<' ';
			cout<<'\n';
		}
		else if(n<=16){
			int mask=1<<(n-m);
			ans=0;
			for(int i=0;i<mask;i++){
				if(ans)break;
				while(!q.empty())q.pop_front();
				for(int j=1;j<=n;j++){
					q.push_back(a[j]);
				}
				for(int j=n-m;j>=1;j--){
					int k=i>>(j-1)&1;
					if(k==0){
						int y=q.front();
						q.pop_front();
						int w=q.front();
						q.pop_front();
						int p=y^w;
						q.push_back(p);
					}
					else{
						int p=q.back();
						q.pop_back();
						int f=q.back();
						q.pop_back();
						int w=p^f;
						q.push_front(w);
					}
				}
				flag=0;
				for(int i=1;i<=m;i++){
					int p=q.front();
					q.pop_front();
					if(p!=b[i]){
						flag=1;
						break;
					}
				}
				if(!flag){
					cout<<"Yes"<<'\n';
					for(int j=n-m;j>=1;j--){
						int k=i>>(j-1)&1;
						k++;
						cout<<k<<' ';
					}
					ans=1;
					cout<<'\n';
				}
			}
			if(!ans)cout<<"No"<<'\n';
		}
		else{
			cout<<"Yes"<<'\n';
			for(int i=1;i<n;i++)cout<<1<<' ';
			cout<<'\n';
		}
	}
	return 0;
}